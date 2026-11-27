import struct

with open(r'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

target = 0x00317B48
hi = 0x0031
lo = 0x7B48

for off in range(0x1000, 0x4B0000, 4):
    insn = struct.unpack_from('<I', elf, off)[0]
    if (insn >> 26) == 0x0F and (insn & 0xFFFF) == hi: # lui
        reg = (insn >> 16) & 0x1F
        cv = 0x100000 + (off - 0x1000)
        for d in range(4, 32, 4):
            insn2 = struct.unpack_from('<I', elf, off + d)[0]
            op2 = insn2 >> 26
            rs2 = (insn2 >> 21) & 0x1F
            imm2 = insn2 & 0xFFFF
            if (op2 == 0x09 or op2 == 0x0D) and rs2 == reg and imm2 == lo:
                cv2 = cv + d
                print(f"Found lui/addiu at 0x{cv:08X} / 0x{cv2:08X}")
