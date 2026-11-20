import struct

with open('Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

def a2o(a): return a - 0x100000 + 0x1000

for a in range(0x004E1850, 0x004E18B0, 4):
    val = struct.unpack('<I', elf[a2o(a):a2o(a)+4])[0]
    s = []
    if 0x100000 <= val <= 0x536a08:
        for b in elf[a2o(val):a2o(val)+48]:
            if b == 0: break
            if 32 <= b <= 126: s.append(chr(b))
            else:
                s = []
                break
    print(f'0x{a:08X}: 0x{val:08X} {"".join(s)}')
