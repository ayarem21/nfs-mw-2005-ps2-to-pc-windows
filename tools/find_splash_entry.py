import struct

with open(r'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/NFS/ZDIR.BIN', 'rb') as f:
    zdir = f.read()

target_sec = 407279789 // 2048
print(f"Target sector in arc 2: {target_sec}")
cnt = len(zdir) // 24
for i in range(cnt):
    h, arc, sec, sz, dec_sz, pad = struct.unpack('<IIIIII', zdir[i*24:(i+1)*24])
    if arc == 2:
        sec_end = sec + (sz + 2047) // 2048
        if sec <= target_sec < sec_end:
            print(f"MATCH: Entry #{i}: hash=0x{h:08X} arc={arc} sec={sec}..{sec_end} sz={sz} dec_sz={dec_sz}")
