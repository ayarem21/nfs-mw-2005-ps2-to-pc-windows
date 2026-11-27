with open(r"nfs-mw-pc/config/funcmap.csv", "r") as f:
    for line in f:
        if line.startswith("002BA") or line.startswith("002B9") or line.startswith("002BB"):
            print(line.strip())
