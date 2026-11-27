import re

def calcHash(s):
    h = 0xFFFFFFFF
    for c in s.upper().replace('/', '\\'):
        h = (((h << 5) + h) + ord(c)) & 0xFFFFFFFF
    return h

with open(r'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

strings = re.findall(b'[a-zA-Z0-9_\\\\/.]{4,}', elf)
target = 0x14C5A53D
for s in strings:
    st = s.decode('latin1')
    if calcHash(st) == target:
        print(f"MATCH FROM ELF: '{st}' -> 0x{target:08X}")
        break
else:
    print("Not found directly in ELF strings, testing variants...")
    for ext in ['.BUN', '.LZC', '.BIN', '.FNG']:
        for prefix in ['FRONTEND\\', 'GLOBAL\\', 'CARS\\', '']:
            for name in ['FRONTA', 'FRONTB', 'FRONTEND', 'FRONTS', 'SPLASH', 'MW_SPLASH', 'FRONT_A', 'FE']:
                full = prefix + name + ext
                if calcHash(full) == target:
                    print(f"MATCH: '{full}' -> 0x{target:08X}")
