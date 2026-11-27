import struct

zz2_path = r"Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/NFS/ZZDATA2.BIN"

with open(zz2_path, "rb") as f:
    f.seek(198871 * 2048)
    data = f.read(3400920)

print(f"Total bytes in Entry #107: {len(data)}")

pos = 0
jdlz_blocks = []
while True:
    pos = data.find(b"JDLZ", pos)
    if pos == -1: break
    flags, ver, hdr, uncomp, comp = struct.unpack_from("<BBHII", data, pos + 4)
    jdlz_blocks.append((pos, flags, ver, hdr, uncomp, comp))
    pos += 4

print(f"Found {len(jdlz_blocks)} JDLZ blocks in Entry #107:")
for b in jdlz_blocks:
    print(f"  Offset 0x{b[0]:06X}: flags=0x{b[1]:X} ver={b[2]} hdr={b[3]} uncomp={b[4]} comp={b[5]}")
