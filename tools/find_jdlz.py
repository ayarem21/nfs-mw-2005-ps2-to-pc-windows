with open(r"Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57", "rb") as f:
    elf = f.read()

idx = 0
while True:
    idx = elf.find(b"JDLZ", idx)
    if idx == -1: break
    print(f"Found 'JDLZ' in SLES at file offset 0x{idx:X}")
    idx += 4
