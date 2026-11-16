#!/usr/bin/env python3
"""
merge_funcmap_prologs.py - Global audit and merger of broken prologue splits in funcmap.csv

1. Extracts all valid target addresses (pointers in .rodata/.data/etc. and JAL targets)
   to ensure zero callable function pointers are ever lost or unmapped.
2. Pass 1: Merges orphan preambles (size <= 48 bytes, 100% straight-line code, no branches/jumps)
   with their following function body that starts with stack allocation (addiu $sp, $sp, -imm).
3. Pass 2: Safely adjusts boundaries where genuine preamble instructions (lui, move, mtc1)
   were stranded at the tail of a preceding function after its `jr $ra` delay slot,
   strictly rejecting previous function epilogues (addiu $sp, $sp, +imm) and never moving
   away from referenced target addresses.
4. Validates 100% coverage, 0 gaps, 0 overlaps, and zero lost callable targets.
"""
import sys
import struct
from pathlib import Path

def get_word(data, va):
    off = va - 0x100000 + 0x1000
    if off < 0 or off + 4 > len(data):
        return None
    return struct.unpack('<I', data[off:off+4])[0]

def analyze_and_merge(elf_path, funcmap_path, dry_run=True):
    with open(elf_path, 'rb') as ef:
        elf_data = ef.read()

    # Collect all pointers in ELF within code range
    pointers = set()
    for j in range(0, len(elf_data) - 3, 4):
        val = struct.unpack('<I', elf_data[j:j+4])[0]
        if 0x00100000 <= val < 0x00580000:
            pointers.add(val)

    # Collect all JAL targets
    jal_targets = set()
    for va in range(0x00100000, 0x00580000, 4):
        w = get_word(elf_data, va)
        if w is not None and (w >> 26) == 3:
            tgt = (va & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            jal_targets.add(tgt)

    all_targets = pointers | jal_targets
    print(f"Collected {len(pointers)} data pointers and {len(jal_targets)} JAL targets ({len(all_targets)} total)")

    with open(funcmap_path, 'r', encoding='utf-8') as mf:
        lines = [l.strip() for l in mf if l.strip()]

    header = lines[0]
    funcs = []
    for l in lines[1:]:
        parts = l.split(',')
        funcs.append({
            'name': parts[0],
            'start': int(parts[1], 16),
            'end': int(parts[2], 16),
            'size': int(parts[3])
        })

    orig_starts = set(f['start'] for f in funcs)

    # Pass 1: Merge orphan preambles into following function
    merged_count = 0
    new_funcs = []
    i = 0
    while i < len(funcs):
        curr = funcs[i]
        
        if i + 1 < len(funcs) and curr['size'] <= 48:
            nxt = funcs[i + 1]
            if curr['end'] == nxt['start']:
                # Scan curr for branches, returns, or jumps
                has_branch = False
                for va in range(curr['start'], curr['end'], 4):
                    w = get_word(elf_data, va)
                    if w is None:
                        continue
                    op = w >> 26
                    if op in (1, 2, 3, 4, 5, 6, 7, 20, 21, 22, 23) or w == 0x03E00008 or (w & 0xFC00003F) == 9:
                        has_branch = True
                        break
                
                # Check if next function starts with stack allocation addiu $sp, $sp, -imm
                w_next = get_word(elf_data, nxt['start'])
                is_sp_alloc = (w_next is not None and (w_next & 0xFFFF0000) == 0x27BD0000 and (w_next & 0x8000) != 0)
                
                # Safety: nxt['start'] must NOT be an external target
                if not has_branch and is_sp_alloc and nxt['start'] not in all_targets:
                    merged = {
                        'name': curr['name'],
                        'start': curr['start'],
                        'end': nxt['end'],
                        'size': nxt['end'] - curr['start']
                    }
                    new_funcs.append(merged)
                    merged_count += 1
                    i += 2
                    continue

        new_funcs.append(curr)
        i += 1

    print(f"Pass 1: Total functions originally: {len(funcs)}")
    print(f"Pass 1: Orphan prologues merged: {merged_count}")
    print(f"Pass 1: Remaining functions: {len(new_funcs)}")

    # Pass 2: Refined boundary adjustment for stranded preambles after jr $ra
    adjusted_count = 0
    for i in range(1, len(new_funcs)):
        curr = new_funcs[i]
        prev = new_funcs[i-1]
        if prev['end'] != curr['start']:
            continue
        
        w_curr_start = get_word(elf_data, curr['start'])
        if w_curr_start is not None and (w_curr_start & 0xFFFF0000) == 0x27BD0000 and (w_curr_start & 0x8000) != 0:
            last_jr = None
            for va in range(curr['start'] - 8, max(prev['start'] - 4, curr['start'] - 128), -4):
                w = get_word(elf_data, va)
                if w == 0x03E00008:
                    last_jr = va
                    break
            
            if last_jr is not None:
                delay_slot = last_jr + 4
                gap_addrs = list(range(delay_slot + 4, curr['start'], 4))
                preamble_addrs = []
                seen_non_nop = False
                for va in gap_addrs:
                    w = get_word(elf_data, va)
                    if w != 0:
                        seen_non_nop = True
                    if seen_non_nop:
                        preamble_addrs.append((va, w))
                
                # If there are 1 to 8 straight-line preamble instructions
                if preamble_addrs and len(preamble_addrs) <= 8:
                    new_split = preamble_addrs[0][0]
                    has_branch = False
                    has_sp_dealloc = False
                    for va, w in preamble_addrs:
                        op = w >> 26
                        if op in (1, 2, 3, 4, 5, 6, 7, 20, 21, 22, 23) or w == 0x03E00008 or (w & 0xFC00003F) == 9:
                            has_branch = True
                            break
                        # Strict check: never treat previous function's stack restore as a preamble
                        if (w & 0xFFFF0000) == 0x27BD0000 and (w & 0x8000) == 0:
                            has_sp_dealloc = True
                            break

                    if not has_branch and not has_sp_dealloc:
                        # Strict target check: never move away from a referenced target address
                        if curr['start'] in all_targets and new_split not in all_targets:
                            continue

                        prev['end'] = new_split
                        prev['size'] = prev['end'] - prev['start']
                        curr['start'] = new_split
                        curr['size'] = curr['end'] - curr['start']
                        curr['name'] = f"sub_{new_split:08X}"
                        adjusted_count += 1

    print(f"Pass 2: Genuine preambles adjusted: {adjusted_count}")

    # Validation:
    new_starts = set(f['start'] for f in new_funcs)
    lost_targets = (orig_starts - new_starts) & all_targets
    if lost_targets:
        print(f"ERROR: {len(lost_targets)} callable targets were lost! Example: {[hex(x) for x in list(lost_targets)[:5]]}", file=sys.stderr)
        return False

    print("Integrity check PASSED: 0 callable targets lost!")

    for i in range(len(new_funcs) - 1):
        if new_funcs[i]['end'] != new_funcs[i+1]['start']:
            if new_funcs[i]['end'] == 0x004BE9C0 and new_funcs[i+1]['start'] == 0x00510680:
                continue # Known section gap between .text and .over
            print(f"ERROR: Gap/overlap between {new_funcs[i]['name']} (end=0x{new_funcs[i]['end']:08X}) and {new_funcs[i+1]['name']} (start=0x{new_funcs[i+1]['start']:08X})", file=sys.stderr)
            return False
        if new_funcs[i]['size'] <= 0:
            print(f"ERROR: Non-positive size in {new_funcs[i]['name']}", file=sys.stderr)
            return False

    print(f"Total verified functions: {len(new_funcs)}")

    if not dry_run:
        out_path = funcmap_path
        with open(out_path, 'w', encoding='utf-8', newline='\n') as out:
            out.write(header + '\n')
            for f in new_funcs:
                out.write(f"{f['name']},0x{f['start']:08X},0x{f['end']:08X},{f['size']}\n")
        print(f"Wrote updated funcmap to {out_path}")
    return True

if __name__ == '__main__':
    elf = Path("Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57")
    funcmap = Path("nfs-mw-pc/config/funcmap.csv")
    dry = "--apply" not in sys.argv
    success = analyze_and_merge(elf, funcmap, dry_run=dry)
    if not success:
        sys.exit(1)
