with open('e:/recompile/ps2/need for speed most wanted/nfs-mw-pc/logs/ejecutar.log', 'r', encoding='utf-8', errors='ignore') as f:
    lines = f.readlines()

for i, l in enumerate(lines):
    if 'frame_' in l or 'frame0' in l or 'dump-font' in l or 'dump-frame' in l or 'nb=' in l or 'nonBlack' in l:
        print(f"[{i}] {l.strip()}")
