import struct

elf_path = r'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57'
with open(elf_path, 'rb') as f:
    elf = f.read()

target = 0x00317158
jal_word = (0x03 << 26) | ((target >> 2) & 0x03FFFFFF)

for i in range(0, len(elf)-4, 4):
    w = struct.unpack_from('<I', elf, i)[0]
    if w == jal_word:
        vaddr = 0x00100000 + i - 0x1000
        # Check preceding 8 instructions for a1
        words = [struct.unpack_from('<I', elf, p)[0] for p in range(max(0, i-32), i+4, 4)]
        hex_words = ' '.join(f'0x{x:08X}' for x in words)
        print(f'JAL to SetState at 0x{vaddr:08X}: {hex_words}')
