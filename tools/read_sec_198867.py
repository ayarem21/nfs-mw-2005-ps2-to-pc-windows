with open(r'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/NFS/ZZDATA2.BIN', 'rb') as f:
    f.seek(198867 * 2048)
    head = f.read(256)
    print("Header at sector 198867:", head[:64])
    try:
        import struct
        print("Unpacked:", struct.unpack("<IIII", head[:16]))
    except Exception as e:
        print(e)
