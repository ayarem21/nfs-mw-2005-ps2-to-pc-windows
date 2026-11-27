import struct

path = "Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/NFS/ZZDATA2.BIN"
with open(path, "rb") as f:
    f.seek(198871 * 2048)
    data = f.read(4096)

print("At 198871 first 32 bytes:", data[:32])
if data[:4] == b'JDLZ':
    magic, ver, flags, pad, uncomp_sz, comp_sz = struct.unpack('<4sBBHII', data[:16])
    print(f"JDLZ: magic={magic} ver={ver} flags={flags} uncomp_sz={uncomp_sz} comp_sz={comp_sz}")
