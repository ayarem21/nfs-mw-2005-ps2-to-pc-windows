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
    for b in elf[off:off+128]:
        if b == 0:
            break
        if 32 <= b <= 126:
            s.append(chr(b))
        else:
            return ''
    return ''.join(s)

# Check lui/addiu, lui/ori, lui/lw around 0x00244608
for a in range(0x00244608, 0x002448D0 - 4, 4):
    w1 = struct.unpack('<I', elf[a2o(a):a2o(a)+4])[0]
    w2 = struct.unpack('<I', elf[a2o(a+4):a2o(a+4)+4])[0]
    op1, op2 = w1 >> 26, w2 >> 26
    # lui is 15 (0x0F)
    if op1 == 15:
        rt1 = (w1 >> 16) & 0x1F
        imm1 = w1 & 0xFFFF
        # addiu is 9 (0x09), ori is 13 (0x0D), lw is 35 (0x23)
        if op2 in (9, 13, 35):
            rs2 = (w2 >> 21) & 0x1F
            imm2 = struct.unpack('<h', struct.pack('<H', w2 & 0xFFFF))[0] if op2 in (9, 35) else (w2 & 0xFFFF)
            if rt1 == rs2:
                target = (imm1 << 16) + imm2
                s = get_str(target)
                if s:
                    print(f'0x{a:08X}: op={op2} target=0x{target:08X} str="{s}"')

# Also inspect callers and targets of 0x00244608
print('\nFunctions called by 0x00244608:')
for a in range(0x00244608, 0x002448D0, 4):
    w = struct.unpack('<I', elf[a2o(a):a2o(a)+4])[0]
    if (w >> 26) == 3: # JAL
        target = (w & 0x03FFFFFF) << 2
        # Check if target has string references
        for t_a in range(target, min(target + 80, 0x536a08), 4):
            tw = struct.unpack('<I', elf[a2o(t_a):a2o(t_a)+4])[0]
            if (tw >> 26) == 15:
                imm = (tw & 0xFFFF) << 16
                for s_a in range(imm, imm + 0x10000, 4):
                    s = get_str(s_a)
                    if len(s) > 4 and ('FE' in s or 'Movie' in s or 'Screen' in s or 'FEng' in s or 'UI' in s):
                        print(f'  0x{target:08X} has string: "{s}"')
                        break
