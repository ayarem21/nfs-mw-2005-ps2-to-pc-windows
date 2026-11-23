with open('Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

import struct
p_offset = 0x1000
p_vaddr = 0x100000

# Search through the whole executable .text (up to 0x4B0000)
# Tracking lui register values
regs = [0] * 32

for i in range(0, 0x450000, 4):
    word = struct.unpack_from('<I', elf, p_offset + i)[0]
    op = word >> 26
    rs = (word >> 21) & 0x1F
    rt = (word >> 16) & 0x1F
    imm = word & 0xFFFF
    simm = struct.unpack_from('<h', elf, p_offset + i)[0] # Note: offset within instruction for little-endian: low 16 bits is word & 0xFFFF
    if imm >= 0x8000:
        simm = imm - 0x10000
    else:
        simm = imm

    if op == 0x0F: # lui
        regs[rt] = imm << 16
    elif op == 0x09: # addiu
        addr = (regs[rs] + simm) & 0xFFFFFFFF
        if 0x0056E800 <= addr <= 0x0056E880:
            print(f'addiu at 0x{p_vaddr+i:08X} computes 0x{addr:08X}')
    elif op == 0x23: # lw
        addr = (regs[rs] + simm) & 0xFFFFFFFF
        if 0x0056E800 <= addr <= 0x0056E880:
            print(f'lw at 0x{p_vaddr+i:08X} from 0x{addr:08X}')
    elif op == 0x2B: # sw
        addr = (regs[rs] + simm) & 0xFFFFFFFF
        if 0x0056E800 <= addr <= 0x0056E880:
            print(f'sw at 0x{p_vaddr+i:08X} to 0x{addr:08X}')
    elif op == 0x0D: # ori
        addr = regs[rs] | imm
        if 0x0056E800 <= addr <= 0x0056E880:
            print(f'ori at 0x{p_vaddr+i:08X} computes 0x{addr:08X}')
