import struct

with open(r'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

text_vaddr = 0x00100000
text_off = 0x1000
text_size = 3926464

for i in range(0, text_size, 4):
    off = text_off + i
    vaddr = text_vaddr + i
    inst = struct.unpack_from('<I', elf, off)[0]
    imm = inst & 0xFFFF
    if imm in [0x79B8, 0x7978, 0x7CA0]:
        op = (inst >> 26) & 0x3F
        print(f"  vaddr=0x{vaddr:08X}: inst=0x{inst:08X} imm=0x{imm:04X} op={op}")
