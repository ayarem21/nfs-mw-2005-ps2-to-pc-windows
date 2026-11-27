import os, glob

game_dir = "Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2"
targets = [b"MW_LS_Splash", b"WS_MW_LS_Splash", b"MW_LS", b"loading_boot.fng"]

for root, dirs, files in os.walk(game_dir):
    for fn in files:
        fp = os.path.join(root, fn)
        sz = os.path.getsize(fp)
        try:
            with open(fp, "rb") as f:
                # search in chunks or whole file if < 50MB
                if sz < 100 * 1024 * 1024:
                    data = f.read()
                    for t in targets:
                        idx = data.find(t)
                        if idx != -1:
                            print(f"Found {t.decode()} in {fn} (size={sz}) at offset 0x{idx:X}")
                else:
                    # big file: search in 10MB chunks with overlap
                    pos = 0
                    chunk_sz = 10 * 1024 * 1024
                    overlap = 256
                    while pos < sz:
                        f.seek(pos)
                        chunk = f.read(chunk_sz + overlap)
                        for t in targets:
                            idx = chunk.find(t)
                            if idx != -1:
                                print(f"Found {t.decode()} in {fn} (size={sz}) at offset 0x{pos + idx:X}")
                        pos += chunk_sz
        except Exception as e:
            print(f"Error reading {fn}: {e}")
