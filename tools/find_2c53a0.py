target = 0x002C53A0
with open(r"nfs-mw-pc/config/funcmap.csv", "r") as f:
    for line in f:
        parts = line.strip().split(',')
        if len(parts) >= 3 and parts[1].startswith('0x'):
            try:
                s = int(parts[1], 16)
                e = int(parts[2], 16)
                if s <= target < e:
                    print("Found in funcmap:", line.strip())
            except:
                pass
