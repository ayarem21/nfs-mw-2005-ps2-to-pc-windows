import struct

with open(r'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

# Search for lw $t, 0x34($s) followed by jalr $t
for off in range(0x1000, 0x4B0000, 4):
    insn = struct.unpack_from('<I', elf, off)[0]
    op = insn >> 26
    simm = insn & 0xFFFF
    if op == 0x23 and (simm == 0x34 or simm == 0x38): # lw
        rt = (insn >> 16) & 0x1F
        cv = 0x100000 + (off - 0x1000)
        # scan next 10 instructions for jalr using rt
        for d in range(4, 40, 4):
            insn2 = struct.unpack_from('<I', elf, off + d)[0]
            op2 = insn2 >> 26
            funct2 = insn2 & 0x3F
            rs2 = (insn2 >> 21) & 0x1F
            if op2 == 0 and funct2 == 9 and rs2 == rt: # jalr
                cv2 = cv + d
                print(f"Found lw 0x{simm:02X} at 0x{cv:08X} and jalr at 0x{cv2:08X}")
