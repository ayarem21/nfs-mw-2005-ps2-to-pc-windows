import struct, sys

target = int(sys.argv[1], 0) if len(sys.argv) > 1 else 0x003145D8
with open(r'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

jal_target = 0x0C000000 | ((target & 0x0FFFFFFC) >> 2)
print(f"Searching for jal 0x{target:08X} (opcode 0x{jal_target:08X})")

for off in range(0x1000, len(elf) - 4, 4):
    insn = struct.unpack_from('<I', elf, off)[0]
    if insn == jal_target:
        cvaddr = 0x100000 + (off - 0x1000)
        print(f"  Found JAL at vaddr 0x{cvaddr:08X}")
