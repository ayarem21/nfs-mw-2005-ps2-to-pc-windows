elf_path = 'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57'
with open(elf_path, 'rb') as f:
    elf = f.read()

terms = [b'FRONTB', b'FRONTA', b'FRONTEND', b'MW_LS_Splash', b'WS_MW_LS', b'Splash.fng']
for t in terms:
    idx = 0
    while True:
        pos = elf.find(t, idx)
        if pos == -1: break
        # Calculate VA
        va = 0x00100000 + (pos - 0x1000)  # rough VA in first PT_LOAD
        print(f"Term {t.decode()} at file offset 0x{pos:08X} (~VA 0x{va:08X})")
        idx = pos + len(t)
