import os

log_path = "e:/recompile/ps2/need for speed most wanted/nfs-mw-pc/logs/ejecutar.log"
with open(log_path, "r", encoding="utf-8", errors="ignore") as f:
    lines = f.readlines()

print(f"Total lines: {len(lines)}")
points = [0, 500, 1000, 1500, 2000, 2500, 3000, 3200, 3500, len(lines)-50, len(lines)-1]
for i in points:
    if 0 <= i < len(lines):
        print(f"Line {i}: {lines[i].strip()[:90]}")
