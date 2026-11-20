import sys

funcmap = open("nfs-mw-pc/config/funcmap.csv").read().splitlines()
targets = [int(x, 0) for x in sys.argv[1:]]

for t in targets:
    found = False
    for line in funcmap[1:]:
        parts = line.split(",")
        if len(parts) >= 3:
            try:
                name = parts[0]
                start = int(parts[1], 0)
                end = int(parts[2], 0)
                if start <= t < end:
                    print(f"0x{t:08X} in {name} [0x{start:08X} - 0x{end:08X}] (offset +0x{t - start:X})")
                    found = True
                    break
            except: pass
    if not found:
        print(f"0x{t:08X} NOT found in funcmap.csv")
