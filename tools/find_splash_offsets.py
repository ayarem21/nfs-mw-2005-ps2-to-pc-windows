import os
import struct

bin_path = r"Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/NFS/ZZDATA2.BIN"

print("Scanning ZZDATA2.BIN for 'Splash' occurrences...")
with open(bin_path, 'rb') as f:
    # Read in 64MB blocks
    block_size = 64 * 1024 * 1024
    offset = 0
    while True:
        chunk = f.read(block_size)
        if not chunk:
            break
        pos = 0
        while True:
            idx = chunk.find(b"Splash", pos)
            if idx == -1:
                break
            abs_off = offset + idx
            # grab 128 bytes around
            start = max(0, idx - 64)
            end = min(len(chunk), idx + 64)
            context = chunk[start:end]
            # print printable strings
            pstr = ''.join(chr(b) if 32 <= b < 127 else '.' for b in context)
            print(f"  At 0x{abs_off:08X}: {pstr}")
            pos = idx + 1
        offset += len(chunk)
