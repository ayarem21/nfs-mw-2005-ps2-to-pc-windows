import struct

with open('Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

def a2o(a):
    return a - 0x100000 + 0x1000

def get_str(addr):
    if addr < 0x100000 or addr > 0x536a08:
        return ''
    off = a2o(addr)
    s = []
    for b in elf[off:off+64]:
        if b == 0:
            break
        s.append(chr(b))
    return ''.join(s)

print("FrontEnd Screen Table at 0x0056F700:")
for a in range(0x0056F700, 0x0056F900, 8):
    name_p = struct.unpack('<I', elf[a2o(a):a2o(a)+4])[0]
    func_p = struct.unpack('<I', elf[a2o(a+4):a2o(a+4)+4])[0]
    if name_p == 0 and func_p == 0:
        break
    s = get_str(name_p)
    print(f'  Screen "{s}" (0x{name_p:08X}) -> creator 0x{func_p:08X}')
