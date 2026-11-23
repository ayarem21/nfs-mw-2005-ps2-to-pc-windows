import struct
import re

zz2_path = r"Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/NFS/ZZDATA2.BIN"

# Entry 107 is FRONTB.LZC: sec=198871 size=3400920
with open(zz2_path, 'rb') as f:
    f.seek(198871 * 2048)
    frontb_comp = f.read(3400920)

uncomp_len = struct.unpack_from('<I', frontb_comp, 8)[0]
src = frontb_comp[16:]
dst = bytearray()
src_idx = 0

while src_idx < len(src) and len(dst) < uncomp_len:
    ctrl = src[src_idx]
    src_idx += 1
    for bit in range(8):
        if len(dst) >= uncomp_len or src_idx >= len(src):
            break
        if (ctrl & (1 << bit)) == 0:
            dst.append(src[src_idx])
            src_idx += 1
        else:
            if src_idx + 1 >= len(src): break
            b1 = src[src_idx]
            b2 = src[src_idx+1]
            src_idx += 2
            offset = ((b2 & 0xF0) << 4) | b1
            length = (b2 & 0x0F) + 3
            start = len(dst) - offset
            if start < 0:
                continue
            for _ in range(length):
                if start < len(dst):
                    dst.append(dst[start])
                else:
                    dst.append(0)
                start += 1

print(f"Decompressed {len(dst)} bytes of FRONTB.LZC")

# Search for all .fng strings in dst
fng_screens = set()
for m in re.finditer(rb'[\w_]+\.fng', dst, re.IGNORECASE):
    fng_screens.add(m.group().decode('latin1'))

print(f"Found {len(fng_screens)} unique .fng filenames in decompressed FRONTB.LZC:")
for s in sorted(fng_screens):
    print("  ", s)
