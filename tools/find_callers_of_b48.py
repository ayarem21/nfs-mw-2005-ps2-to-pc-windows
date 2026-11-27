import struct

with open(r'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

target = 0x00317B48
# jal target opcode: 0x0C000000 | (target >> 2)
jal_target = 0x0C000000 | ((target & 0x0FFFFFFC) >> 2)
print(f"Searching for jal 0x{target:08X} (opcode 0x{jal_target:08X})")

for off in range(0x1000, len(elf) - 4, 4):
    insn = struct.unpack_from('<I', elf, off)[0]
    if insn == jal_target:
        cvaddr = 0x100000 + (off - 0x1000)
        print(f"  Found JAL at vaddr 0x{cvaddr:08X}")
        # print context
        for d in range(-16, 20, 4):
            insn2 = struct.unpack_from('<I', elf, off + d)[0]
            print(f"    0x{cvaddr+d:08X}: 0x{insn2:08X}")

# Also search for function pointer references
target_bytes = struct.pack('<I', target)
idx = 0
while True:
    idx = elf.find(target_bytes, idx)
    if idx == -1: break
    cvaddr = 0x100000 + (idx - 0x1000)
    print(f"  Found pointer to 0x{target:08X} at vaddr 0x{cvaddr:08X}")
    idx += 4
