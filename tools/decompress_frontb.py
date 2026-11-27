import os, struct

zz2_path = r"Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/NFS/ZZDATA2.BIN"

with open(zz2_path, "rb") as f:
    f.seek(198871 * 2048)
    frontb_comp = f.read(3400920)

print("First 32 bytes:", [hex(b) for b in frontb_comp[:32]])

def decompress_jdlz(data):
    if len(data) < 16 or data[:4] != b'JDLZ':
        return None
    flags = data[4]
    version = data[5]
    header_size = struct.unpack_from('<H', data, 6)[0]
    uncompressed_len = struct.unpack_from('<I', data, 8)[0]
    compressed_len = struct.unpack_from('<I', data, 12)[0]
    print(f"JDLZ header: flags=0x{flags:X} ver={version} hdrSize={header_size} uncomp={uncompressed_len} comp={compressed_len}")
    
    src = data[header_size:]
    dst = bytearray()
    src_idx = 0
    
    while src_idx < len(src) and len(dst) < uncompressed_len:
        ctrl = src[src_idx]
        src_idx += 1
        for bit in range(8):
            if len(dst) >= uncompressed_len or src_idx >= len(src):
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
    return bytes(dst)

decomp = decompress_jdlz(frontb_comp)
print("Decompressed size:", len(decomp) if decomp else 0)

if decomp:
    print("Searching for strings in decomp (len=%d):" % len(decomp))
    idx = 0
    fngs = set()
    while True:
        idx = decomp.find(b".fng", idx)
        if idx == -1: break
        # find start of string
        s_start = idx
        while s_start > 0 and 32 <= decomp[s_start-1] < 127:
            s_start -= 1
        s_end = idx + 4
        fng_name = decomp[s_start:s_end].decode('ascii', errors='ignore')
        fngs.add((s_start, fng_name))
        idx += 4
    print("Found %d FNG references in decompressed FRONTB.LZC:" % len(fngs))
    for off, name in sorted(fngs):
        print("  0x%06X: %s" % (off, name))
