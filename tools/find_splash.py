import os

path = r"Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/NFS"
target = b"MW_LS_Splash"

for root, dirs, files in os.walk(path):
    for f in files:
        fpath = os.path.join(root, f)
        print(f"Checking {fpath}...")
        try:
            with open(fpath, "rb") as fp:
                offset = 0
                chunk_size = 16 * 1024 * 1024
                prev = b""
                while True:
                    chunk = fp.read(chunk_size)
                    if not chunk:
                        break
                    buf = prev + chunk
                    if target in buf:
                        pos = 0
                        while True:
                            idx = buf.find(target, pos)
                            if idx == -1: break
                            global_pos = offset - len(prev) + idx
                            print(f"  FOUND {target} in {fpath} at 0x{global_pos:X}")
                            pos = idx + len(target)
                    prev = chunk[-64:]
                    offset += len(chunk)
        except Exception as e:
            print(f"Error {fpath}: {e}")
