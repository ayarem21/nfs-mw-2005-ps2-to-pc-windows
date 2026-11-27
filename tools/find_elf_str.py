with open(r'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

for addr in [0x004EE8C8, 0x004EE8E0, 0x004EE900, 0x004EE918]:
    file_off = 0x1000 + (addr - 0x00100000)
    s = elf[file_off:file_off+32]
    # null terminate
    s_clean = s.split(b'\x00')[0]
    print(f"0x{addr:08X} (file offset 0x{file_off:08X}): '{s_clean.decode('latin1')}'")
