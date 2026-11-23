import struct

zdir_path = r"Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/NFS/ZDIR.BIN"

with open(zdir_path, 'rb') as f:
    data = f.read()

entries = []
num_entries = len(data) // 24
for i in range(num_entries):
    h, file_num, local_sec, tot_sec, size, chk = struct.unpack_from('<IIIIII', data, i * 24)
    entries.append((file_num, local_sec, size, h, i))

# Filter file 2 and sort by sector
file2_entries = [e for e in entries if e[0] == 2]
file2_entries.sort(key=lambda x: x[1])

target_sec = 0x18735BC6 // 2048
print(f"Target sector: {target_sec} (offset 0x18735BC6)")
for i, (fn, sec, size, h, orig_idx) in enumerate(file2_entries):
    end_sec = sec + (size + 2047) // 2048
    if sec <= target_sec < end_sec or abs(sec - target_sec) < 10:
        print(f"  Entry idx={orig_idx:4d} hash=0x{h:08X} sec={sec}..{end_sec} (size={size} bytes)")
