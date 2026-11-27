import struct

with open(r'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

targets = [0x004EE8C8, 0x004EE900, 0x004EE918, 0x004EE778, 0x004EE7D0]

for t in targets:
    lo = t & 0xFFFF
    if lo >= 0x8000:
        hi = ((t >> 16) + 1) & 0xFFFF
    else:
        hi = (t >> 16) & 0xFFFF
    print(f"\nTarget 0x{t:08X} -> hi=0x{hi:04X}, lo=0x{lo:04X}")
    for off in range(0x1000, 0x4B0000, 4):
        insn = struct.unpack_from('<I', elf, off)[0]
        # check lui
        if (insn >> 26) == 0x0F and (insn & 0xFFFF) == hi:
            reg_rt = (insn >> 16) & 0x1F
            vaddr = 0x100000 + (off - 0x1000)
            # scan next 20 instructions for addiu using reg_rt
            for d in range(4, 80, 4):
                insn2 = struct.unpack_from('<I', elf, off + d)[0]
                if (insn2 >> 26) == 0x09: # addiu
                    rs2 = (insn2 >> 21) & 0x1F
                    imm2 = insn2 & 0xFFFF
                    if rs2 == reg_rt and imm2 == lo:
                        vaddr2 = vaddr + d
                        print(f"  Referenced in code: lui at 0x{vaddr:08X}, addiu at 0x{vaddr2:08X}")
