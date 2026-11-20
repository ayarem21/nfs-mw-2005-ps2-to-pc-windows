import struct, sys, os

elf_path = os.path.abspath(r"e:\recompile\ps2\need for speed most wanted\Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57")

with open(elf_path, "rb") as f:
    data = f.read()

def search_target(target_vaddr):
    print(f"=== Searching references to 0x{target_vaddr:08X} ===")
    target_idx = (target_vaddr & 0x0FFFFFFF) >> 2
    jal_insn = struct.pack("<I", 0x0C000000 | target_idx)
    j_insn = struct.pack("<I", 0x08000000 | target_idx)
    ptr_bytes = struct.pack("<I", target_vaddr)
    
    # 1. JAL & J
    for insn_bytes, insn_name in [(jal_insn, "JAL"), (j_insn, "J")]:
        pos = 0
        while True:
            pos = data.find(insn_bytes, pos)
            if pos == -1: break
            vaddr = 0x100000 + (pos - 0x1000)
            print(f"  {insn_name} at vaddr 0x{vaddr:08X}")
            pos += 4

    # 2. Raw 32-bit pointers (in .rodata / .data / vtables / jump tables)
    pos = 0
    while True:
        pos = data.find(ptr_bytes, pos)
        if pos == -1: break
        vaddr = 0x100000 + (pos - 0x1000)
        print(f"  Pointer at vaddr 0x{vaddr:08X}")
        pos += 4

    # 3. lui / addiu or lui / ori pairs
    hi = (target_vaddr >> 16) & 0xFFFF
    lo = target_vaddr & 0xFFFF
    # If signed lo < 0, hi was adjusted by +1 for addiu
    hi_addiu = ((target_vaddr - (lo if lo < 0x8000 else (lo - 0x10000))) >> 16) & 0xFFFF
    
    # Search lui
    # lui $reg, hi : 001111 00000 rrrrr iiiiiiiiiiiiiiii -> 0x3C000000 | (reg << 16) | hi
    for reg in range(1, 32):
        lui1 = struct.pack("<I", 0x3C000000 | (reg << 16) | hi)
        lui2 = struct.pack("<I", 0x3C000000 | (reg << 16) | hi_addiu)
        for lui_pat, desc in set([(lui1, "ori/lui"), (lui2, "addiu/lui")]):
            pos = 0
            while True:
                pos = data.find(lui_pat, pos)
                if pos == -1: break
                # Check next 8 instructions for matching lo
                for offset in range(4, 36, 4):
                    if pos + offset + 4 > len(data): break
                    next_insn = struct.unpack("<I", data[pos+offset:pos+offset+4])[0]
                    op = (next_insn >> 26) & 0x3F
                    rs = (next_insn >> 21) & 0x1F
                    rt = (next_insn >> 16) & 0x1F
                    imm = next_insn & 0xFFFF
                    # addiu: op=9, ori: op=13
                    if (op == 9 and rs == reg and imm == lo) or (op == 13 and rs == reg and imm == lo):
                        vaddr = 0x100000 + (pos - 0x1000)
                        print(f"  LUI/ADDIU sequence at vaddr 0x{vaddr:08X} ($r{reg})")
                        break
                pos += 4

targets = [int(arg, 0) for arg in sys.argv[1:]] if len(sys.argv) > 1 else [0x0026B058, 0x0026B278, 0x003174F0, 0x00317D10]
for t in targets:
    search_target(t)
