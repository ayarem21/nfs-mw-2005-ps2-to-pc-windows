import struct, os

elf_path = os.path.abspath(r"e:\recompile\ps2\need for speed most wanted\Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57")

with open(elf_path, "rb") as f:
    data = f.read()

code_start = 0x1000

# Search for references to 0x003174F0, 0x00317508, 0x00317520, etc.
# in the whole data and code!
import struct
for target in [0x003174F0, 0x00317508, 0x00317520, 0x00317528, 0x00317530, 0x00317538, 0x00317978, 0x00317B48, 0x00317CA0, 0x00317D10]:
    b = struct.pack("<I", target)
    pos = 0
    while True:
        pos = data.find(b, pos)
        if pos == -1: break
        vaddr = 0x100000 + (pos - code_start)
        print(f"Target 0x{target:08X} found at 0x{vaddr:08X}")
        pos += 4
