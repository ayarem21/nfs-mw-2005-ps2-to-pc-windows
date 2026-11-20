import struct

with open('Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

def a2o(a): return a - 0x100000 + 0x1000

def get_str(addr):
    if addr < 0x100000 or addr > 0x536a08: return ''
    off = a2o(addr)
    s = []
    for b in elf[off:off+64]:
        if b == 0: break
        if 32 <= b <= 126: s.append(chr(b))
        else: return ''
    return ''.join(s)

print('Table at 0x0056F870:')
for a in range(0x0056F870, 0x0056F870 + 600, 12):
    f0 = struct.unpack('<I', elf[a2o(a):a2o(a)+4])[0]
    f4 = struct.unpack('<I', elf[a2o(a+4):a2o(a+4)+4])[0]
    f8 = struct.unpack('<I', elf[a2o(a+8):a2o(a+8)+4])[0]
    if f0 == 0 and f4 == 0 and f8 == 0:
        continue
    s0 = get_str(f0)
    s4 = get_str(f4)
    print(f'  0x{a:08X}: f0=0x{f0:08X} ("{s0}") f4=0x{f4:08X} ("{s4}") f8=0x{f8:08X}')
