with open(r"Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57", "rb") as f:
    elf = f.read()

# find which function contains 0x002BAF0C
# let's check funcmap.csv
with open(r"nfs-mw-pc/config/funcmap.csv", "r") as f:
    for line in f:
        parts = line.strip().split(',')
        if len(parts) >= 2:
            try:
                start = int(parts[0], 16)
                end = int(parts[1], 16)
                if start <= 0x002BAF0C < end:
                    print(f"0x002BAF0C is in function: {line.strip()}")
            except:
                pass
