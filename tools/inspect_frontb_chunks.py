import struct

zz2_path = r"Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/NFS/ZZDATA2.BIN"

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

print("First 128 bytes of decompressed FRONTB.LZC:")
for i in range(0, min(128, len(dst)), 16):
    chunk = dst[i:i+16]
    hex_str = " ".join(f"{b:02X}" for b in chunk)
    asc_str = "".join(chr(b) if 32 <= b < 127 else "." for b in chunk)
    print(f"  {i:04X}: {hex_str:<48} | {asc_str}")

# Search for Splash or splash or MW in dst
for s in [b"Splash", b"splash", b"MW_LS", b"WS_MW", b"MainMenu"]:
    idx = 0
    count = 0
    while True:
        idx = dst.find(s, idx)
        if idx == -1: break
        count += 1
        print(f"Found {s} at offset 0x{idx:08X}: {dst[max(0, idx-16):min(len(dst), idx+48)]}")
        idx += len(s)
        if count > 5: break
