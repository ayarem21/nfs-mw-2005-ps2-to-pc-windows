elf_path = 'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57'
with open(elf_path, 'rb') as f:
    elf = f.read()

pos = 0x003EF8B0
raw = elf[pos : pos + 160]
for chunk in raw.split(b'\x00'):
    if chunk:
        print(f"String at ~0x{0x004EE800 + (pos - 0x003EF800):08X}: '{chunk.decode(errors='ignore')}'")
    pos += len(chunk) + 1
