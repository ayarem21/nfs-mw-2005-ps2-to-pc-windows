import struct

zdir_path = r"Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/NFS/ZDIR.BIN"

with open(zdir_path, "rb") as f:
    data = f.read()

entries = []
num_entries = len(data) // 24
for i in range(num_entries):
    w0, w1, w2, w3, w4, w5 = struct.unpack_from("<IIIIII", data, i * 24)
    if w1 == 2:
        entries.append((w2, w3, w4, w0, i))

entries.sort()
print(f"Total entries in arch 2: {len(entries)}")
for e in entries:
    if 195000 <= e[0] <= 205000:
        print(f"  relSec={e[0]:6d} absLBN={e[1]:7d} size={e[2]:8d} (0x{e[2]:06X}) hash=0x{e[3]:08X} entry=#{e[4]}")
