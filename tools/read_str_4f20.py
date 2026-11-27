with open(r'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

addr = 0x004EE720
file_off = 0x1000 + (addr - 0x00100000)
s = elf[file_off:file_off+64]
print(f"0x{addr:08X}: '{s.split(b'\x00')[0].decode('latin1')}'")
