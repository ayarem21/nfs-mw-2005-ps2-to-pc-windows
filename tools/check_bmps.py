import glob, os

logs_dir = "e:/recompile/ps2/need for speed most wanted/nfs-mw-pc/logs"
with open(os.path.join(logs_dir, "frame_latest.bmp"), "rb") as f:
    data = f.read()

# BMP header
width = int.from_bytes(data[18:22], "little")
height = abs(int.from_bytes(data[22:26], "little", signed=True))
print(f"Size: {width} x {height}")

pixels = data[54:]
min_x, max_x = width, 0
min_y, max_y = height, 0
visible_coords = []
for y in range(height):
    for x in range(width):
        idx = (y * width + x) * 4
        b, g, r, a = pixels[idx], pixels[idx+1], pixels[idx+2], pixels[idx+3]
        if b > 10 or g > 10 or r > 10:
            if x < min_x: min_x = x
            if x > max_x: max_x = x
            if y < min_y: min_y = y
            if y > max_y: max_y = y
            visible_coords.append((x, y, r, g, b, a))

print(f"Bounding box: x=[{min_x}..{max_x}], y=[{min_y}..{max_y}], width={max_x-min_x+1}, height={max_y-min_y+1}")
print(f"Total visible pixels: {len(visible_coords)}")
print("Sample coordinates and colors:")
for c in visible_coords[:15]:
    print(f"  x={c[0]}, y={c[1]}, RGBA=({c[2]},{c[3]},{c[4]},{c[5]})")
