import os
import re

game_dir = r"Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/NFS"
patterns = [b"EAlogo", b"Splash", b"Attract", b"MainMenu", b"MC_Bootup", b"Loading"]

print("Scanning game archives for screen names...")
for root, dirs, files in os.walk(game_dir):
    for fn in files:
        if fn.endswith(('.BIN', '.BUN', '.LZC', '.mxb')):
            fpath = os.path.join(root, fn)
            try:
                with open(fpath, 'rb') as f:
                    data = f.read()
                found = []
                for p in patterns:
                    if p in data:
                        found.append(p.decode())
                if found:
                    print(f"  {fn} ({len(data)} bytes): {', '.join(found)}")
            except Exception as e:
                pass
