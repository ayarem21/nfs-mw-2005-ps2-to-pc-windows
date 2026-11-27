import struct

zdir_path = r"Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/NFS/ZDIR.BIN"

with open(zdir_path, "rb") as f:
    data = f.read()

num_entries = len(data) // 24

print("Verifying ZDIR entries (w3 = absolute LBN, w4 = size):")
for i in [106, 107, 0, 1, 2, 3]:
    w0, w1, w2, w3, w4, w5 = struct.unpack_from("<IIIIII", data, i * 24)
    abs_byte_offset = w3 * 2048
    rel_byte_offset = w2 * 2048
    print(f"Entry #{i}: hash=0x{w0:08X} arch={w1} relSec={w2} absLBN={w3} size={w4} (relOff=0x{rel_byte_offset:X}, absOff=0x{abs_byte_offset:X})")
