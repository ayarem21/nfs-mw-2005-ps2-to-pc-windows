import re

def djb2_hash(s: str) -> int:
    h = 0xFFFFFFFF
    normalized = s.upper().replace('/', '\\')
    for c in normalized.encode('latin1'):
        h = (((h << 5) + h) + c) & 0xFFFFFFFF
    return h

target_hash = 0x14C5A53D

print(f"Target hash: 0x{target_hash:08X}")

# Search strings in SLES ELF
with open(r'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

for m in re.finditer(rb'[\w\\/\.\-]{4,64}', elf):
    s = m.group().decode('latin1', errors='ignore')
    if djb2_hash(s) == target_hash:
        print(f"MATCH IN ELF: '{s}'")

# Also check common patterns
prefixes = ['FRONTEND\\', 'GLOBAL\\', 'CARS\\', 'TRACKS\\', 'SOUND\\', 'LANGUAGES\\', '']
names = [
    'FRONTB', 'FRONTEND', 'FRONTA', 'SPLASH', 'MW_SPLASH', 'MW_LS_SPLASH', 'MAINMENU', 'BOOT',
    'FE', 'FE_ATTRIB', 'GLOBAL', 'GLOBALA', 'GLOBALB', 'IN_GAME', 'INGAME', 'UI', 'MENUS',
    'COMMON', 'COMMON_TEXTURES', 'ENGLISH', 'FENG', 'BOOTUP', 'LOAD', 'LOADING'
]
extensions = ['.BUN', '.LZC', '.BIN', '.FNG', '']

for p in prefixes:
    for n in names:
        for ext in extensions:
            cand = f"{p}{n}{ext}"
            if djb2_hash(cand) == target_hash:
                print(f"MATCH CANDIDATE: '{cand}'")
