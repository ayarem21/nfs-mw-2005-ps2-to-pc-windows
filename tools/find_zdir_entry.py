import struct

zdir_path = r"Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/NFS/ZDIR.BIN"

target_offset = 0x18735BC6
target_sec = target_offset // 2048
print(f"Target offset 0x{target_offset:08X} -> sector ~ {target_sec} (0x{target_sec:08X}) in file 2 (ZZDATA2.BIN)")

with open(zdir_path, 'rb') as f:
    data = f.read()

num_entries = len(data) // 24
print(f"Scanning {num_entries} ZDIR entries for entries near sector {target_sec} in file 2...")
for i in range(num_entries):
    h, file_num, local_sec, tot_sec, size, chk = struct.unpack_from('<IIIIII', data, i * 24)
    if file_num == 2 and abs(local_sec - target_sec) < 500:
        print(f"  Entry {i:4d}: hash=0x{h:08X} file={file_num} sec={local_sec} (diff={local_sec - target_sec}) size={size} ({size//1024} KB)")
