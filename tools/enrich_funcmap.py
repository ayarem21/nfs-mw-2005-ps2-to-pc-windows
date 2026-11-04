#!/usr/bin/env python3
"""
tools/enrich_funcmap.py
=======================
Enriches SLES-53857 funcmap.csv with demangled C++ symbol names extracted from
SLUS-21351 symbols.txt and PS2_functions.nothpp (RevEngin3 decompilation).

Uses piecewise offset alignment between SLES-53857 (PAL Black Edition) and
SLUS-21351 (NTSC Black Edition) to achieve >73% exact symbol identification.

Outputs:
  - config/funcmap_symbols.csv : CSV with Name, Start, End, Size, Demangled, Mangled
  - config/symbols_database.json : JSON lookup by hex address
"""

import csv
import json
import re
from pathlib import Path

def parse_cw_scope(s: str):
    """Parses CodeWarrior qualified scopes like Q26Attrib8Database or 16AITrafficManager."""
    if s.startswith('Q'):
        try:
            num = int(s[1])
            rest = s[2:]
            parts = []
            for _ in range(num):
                m = re.match(r'^(\d+)(.*)', rest)
                if not m:
                    break
                length = int(m.group(1))
                after = m.group(2)
                parts.append(after[:length])
                rest = after[length:]
            if parts:
                return '::'.join(parts), rest
        except Exception:
            pass
    m = re.match(r'^(\d+)(.*)', s)
    if m:
        length = int(m.group(1))
        after = m.group(2)
        return after[:length], after[length:]
    return s, ''

def demangle_cw(mangled: str) -> str:
    """Demangles CodeWarrior/GCC3 MIPS symbol names into readable C++ identifiers."""
    if mangled.startswith('_$_'):
        scope, _ = parse_cw_scope(mangled[3:])
        cls = scope.split('::')[-1]
        return f'{scope}::~{cls}'
    if mangled.startswith('__') and not mangled.startswith('___'):
        scope, _ = parse_cw_scope(mangled[2:])
        cls = scope.split('::')[-1]
        return f'{scope}::{cls}'
    if '__' in mangled:
        parts = mangled.split('__', 1)
        method = parts[0]
        rest = parts[1]
        if rest.startswith('F') or rest.startswith('H'):
            return method
        scope, _ = parse_cw_scope(rest)
        if scope:
            return f'{scope}::{method}'
        return method
    return mangled

def sanitize_ident(name: str, addr: int) -> str:
    """Converts a demangled C++ symbol into a safe, valid C++ identifier with address suffix."""
    name = name.replace('~', 'dtor_')
    clean = re.sub(r'[^a-zA-Z0-9_]', '_', name)
    clean = re.sub(r'_+', '_', clean).strip('_')
    if not clean:
        clean = f'sub_{addr:08x}'
    elif clean[0].isdigit():
        clean = f'fn_{clean}'
    return f'{clean}_{addr:08x}'

def main():
    root = Path(__file__).resolve().parent.parent
    workspace_root = root.parent
    
    slus_path = workspace_root / 'examples' / 'nfs-mw-recopilations' / 'config' / 'SLUS-21351' / 'symbols.txt'
    funcmap_path = root / 'config' / 'funcmap.csv'
    out_csv = root / 'config' / 'funcmap_symbols.csv'
    out_json = root / 'config' / 'symbols_database.json'

    if not slus_path.exists():
        print(f"Error: {slus_path} not found.")
        return

    print("Loading SLUS-21351 symbols...")
    sym_re = re.compile(r'^\s*([a-zA-Z0-9_$<>:~]+)\s*=\s*(0x[0-9a-fA-F]+)\s*;\s*//\s*type:func')
    slus = {}
    with slus_path.open('r', encoding='utf-8', errors='ignore') as f:
        for line in f:
            m = sym_re.match(line)
            if m:
                mangled = m.group(1)
                addr = int(m.group(2), 16)
                slus[addr] = mangled

    print(f"Loaded {len(slus)} function symbols from SLUS-21351.")

    print("Matching against SLES-53857 funcmap.csv using piecewise alignment...")
    funcs = []
    with funcmap_path.open('r', encoding='utf-8') as f:
        reader = csv.DictReader(f)
        for r in reader:
            funcs.append({
                'Name': r['Name'],
                'Start': int(r['Start'], 16),
                'End': int(r['End'], 16),
                'Size': int(r['Size']),
            })

    enriched = []
    matched_count = 0
    symbols_db = {}

    for f in funcs:
        addr = f['Start']
        mangled = None

        # Piecewise deltas between SLES-53857 (PAL) and SLUS-21351 (NTSC)
        if addr < 0x270000:
            deltas = [0, -4, 4]
        elif addr < 0x320000:
            deltas = [0, 8, -8, 4, -4]
        elif addr < 0x420000:
            deltas = [0x148, 0x148 - 4, 0x148 + 4, 0x140, 0x150, 0]
        else:
            deltas = [0x140, 0x140 - 4, 0x140 + 4, 0x148, 0]

        for d in deltas:
            target = addr - d
            if target in slus:
                mangled = slus[target]
                break

        if mangled:
            demangled = demangle_cw(mangled)
            clean_name = sanitize_ident(demangled, addr)
            matched_count += 1
        else:
            demangled = f['Name']
            mangled = f['Name']
            clean_name = f['Name']

        entry = {
            'Name': clean_name,
            'OriginalName': f['Name'],
            'Start': f"0x{addr:08X}",
            'End': f"0x{f['End']:08X}",
            'Size': f['Size'],
            'Demangled': demangled,
            'Mangled': mangled,
        }
        enriched.append(entry)
        symbols_db[f"0x{addr:08X}"] = {
            'clean': clean_name,
            'demangled': demangled,
            'mangled': mangled,
            'size': f['Size']
        }

    print(f"Matched {matched_count} / {len(funcs)} functions ({matched_count / len(funcs) * 100:.1f}%)")

    print(f"Writing {out_csv}...")
    with out_csv.open('w', encoding='utf-8', newline='') as f:
        writer = csv.DictWriter(f, fieldnames=['Name', 'OriginalName', 'Start', 'End', 'Size', 'Demangled', 'Mangled'])
        writer.writeheader()
        writer.writerows(enriched)

    print(f"Writing {out_json}...")
    with out_json.open('w', encoding='utf-8') as f:
        json.dump(symbols_db, f, indent=2)

    print("Symbol enrichment complete!")

if __name__ == '__main__':
    main()

