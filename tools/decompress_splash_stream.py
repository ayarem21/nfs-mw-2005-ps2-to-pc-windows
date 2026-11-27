import struct

zz2_path = r"Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/NFS/ZZDATA2.BIN"

offset = 0x18735B86 # in ZZDATA2.BIN

with open(zz2_path, "rb") as f:
    f.seek(offset)
    data = f.read(5000000)

magic = data[:4]
flags, ver, hdr, uncomp_len, comp_len = struct.unpack_from("<BBHII", data, 4)
print(f"JDLZ at 0x{offset:X}: magic={magic} flags={flags} ver={ver} hdr={hdr} uncomp={uncomp_len} comp={comp_len}")

src = data[16:]
dst = bytearray()
src_idx = 0

while src_idx < len(src) and len(dst) < uncomp_len:
    ctrl = src[src_idx]
    src_idx += 1
    for bit in range(8):
        if len(dst) >= uncomp_len or src_idx >= len(src): break
        if (ctrl & (1 << bit)) == 0:
            dst.append(src[src_idx])
            src_idx += 1
        else:
            if src_idx + 1 >= len(src): break
            b1 = src[src_idx]
            b2 = src[src_idx+1]
            src_idx += 2
            off = ((b2 & 0xF0) << 4) | b1
            length = (b2 & 0x0F) + 3
            start = len(dst) - off
            if start < 0: continue
            for _ in range(length):
                if start < len(dst):
                    dst.append(dst[start])
                else:
                    dst.append(0)
                start += 1

print(f"Successfully decompressed {len(dst)} bytes!")
# Scan for chunks in this decompressed stream
pos = 0
chunks = []
while pos + 8 <= len(dst):
    cid, csize = struct.unpack_from('<II', dst, pos)
    if (cid & 0xFFFF0000) == 0x00030000 or (cid & 0xFFFF0000) == 0x80030000:
        name = ""
        if pos + 8 + 64 <= len(dst):
            sub = dst[pos+8:pos+8+64]
            null_pos = sub.find(b'\x00')
            if null_pos > 0:
                try: name = sub[:null_pos].decode('ascii', errors='ignore')
                except: pass
        chunks.append((pos, cid, csize, name))
        pos += 8 + csize
    else:
        pos += 4

print(f"Found {len(chunks)} chunks in this stream:")
for c in chunks:
    print(f"  Offset 0x{c[0]:06X}: ID=0x{c[1]:08X} size={c[2]} name='{c[3]}'")

# Search for Splash strings
for s in [b"Splash", b"splash", b"WS_MW", b"MW_LS", b"START", b"Press"]:
    idx = 0
    while True:
        idx = dst.find(s, idx)
        if idx == -1: break
        print(f"Found string {s} at 0x{idx:X}: {dst[max(0, idx-10):min(len(dst), idx+40)]}")
        idx += len(s)
