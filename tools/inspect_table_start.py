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

print("Scanning backwards from 0x0056F700:")
for a in range(0x0056F600, 0x0056F710, 8):
    w1 = struct.unpack('<I', elf[a2o(a):a2o(a)+4])[0]
    w2 = struct.unpack('<I', elf[a2o(a+4):a2o(a+4)+4])[0]
    s1 = get_str(w1)
    s_desc = f' ("{s1}")' if s1 else ''
    print(f'  0x{a:08X}: w1=0x{w1:08X}{s_desc} w2=0x{w2:08X}')
