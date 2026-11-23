with open('Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/NFS/ZZDATA2.BIN', 'rb') as f:
    f.seek(198871 * 2048)
    comp = f.read(3400920)

# Search for any occurrence of .fng (case-insensitive) in comp
import re
print("Searching for .fng in compressed FRONTB.LZC:")
# It is compressed, but maybe some chunk headers or strings are uncompressed
for m in re.finditer(rb'[\w_]+\.fng', comp, re.IGNORECASE):
    print(' ', m.group().decode())

# Now let's decompress JDLZ
# JDLZ format:
# header: 16 bytes: 'JDLZ', 0x02, 0x10, 0x00, 0x00, uncomp_len (4 bytes), comp_len (4 bytes)
import struct
uncomp_len = struct.unpack_from('<I', comp, 8)[0]
print(f'Uncompressed length: {uncomp_len} bytes')

src = comp[16:]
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
                # invalid or padding
                continue
            for _ in range(length):
                if start < len(dst):
                    dst.append(dst[start])
                else:
                    dst.append(0)
                start += 1

print(f'Decompressed {len(dst)} bytes')
# Search for FNG chunks (ID = 0x00030203)
print("Scanning for 0x00030203 chunks in dst:")
for i in range(0, len(dst) - 64, 4):
    cid = struct.unpack_from('<I', dst, i)[0]
    if cid == 0x00030203:
        csize = struct.unpack_from('<I', dst, i + 4)[0]
        # At offset 0x28 or 0x30 there is a null-terminated string
        raw_str = dst[i+0x20:i+0x60].split(b'\x00')[0]
        # check printable
        pstr = ''.join(chr(b) for b in raw_str if 32 <= b < 127)
        raw_str2 = dst[i+0x30:i+0x70].split(b'\x00')[0]
        pstr2 = ''.join(chr(b) for b in raw_str2 if 32 <= b < 127)
        print(f"  Chunk at 0x{i:08X}: size={csize} str1='{pstr}' str2='{pstr2}'")

