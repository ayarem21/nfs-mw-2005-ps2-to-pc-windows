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

print("Boot Flow Table at 0x0056E800:")
for a in range(0x0056E800, 0x0056E8E0, 4):
    w = struct.unpack('<I', elf[a2o(a):a2o(a)+4])[0]
    s = get_str(w)
    s_desc = f' -> "{s}"' if s else ''
    print(f'  0x{a:08X}: 0x{w:08X}{s_desc}')
