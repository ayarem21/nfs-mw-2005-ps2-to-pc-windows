import struct

with open(r'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

def calcHash(s):
    h = 0xFFFFFFFF
    for c in s.upper().replace('/', '\\'):
        h = (((h << 5) + h) + ord(c)) & 0xFFFFFFFF
    return h

targets = {0x51EB2B73, 0x89C2D30F, 0x9141E080, 0xFE37F292}

# Extract all ASCII strings from ELF
import re
strings = re.findall(b'[a-zA-Z0-9_\\\\/.]{4,}', elf)
print(f"Found {len(strings)} strings")
for s in strings:
    st = s.decode('latin1')
    h = calcHash(st)
    if h in targets:
        print(f"MATCH: '{st}' -> 0x{h:08X}")
