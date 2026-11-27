zz2_path = r"Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/NFS/ZZDATA2.BIN"

offset = 0x18735BBE

with open(zz2_path, "rb") as f:
    f.seek(offset - 128)
    data = f.read(512)

print(f"Hexdump around 0x{offset:08X} in ZZDATA2.BIN:")
for i in range(0, len(data), 16):
    chunk = data[i:i+16]
    hex_str = " ".join(f"{b:02X}" for b in chunk)
    asc_str = "".join(chr(b) if 32 <= b < 127 else "." for b in chunk)
    print(f"  {offset - 128 + i:08X}: {hex_str:<48} | {asc_str}")
