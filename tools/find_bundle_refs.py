import struct, re

with open(r'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

def calcHash(s):
    h = 0xFFFFFFFF
    for c in s.upper().replace('/', '\\'):
        h = (((h << 5) + h) + ord(c)) & 0xFFFFFFFF
    return h

files = [
    'FRONTEND\\FRONTA.BUN',
    'FRONTEND\\FRONTB.LZC',
    'FRONTEND\\FRONTB.BUN',
    'GLOBAL\\GLOBALA.BUN',
    'GLOBAL\\GLOBALB.LZC'
]

for fn in files:
    h = calcHash(fn)
    print(f"\nTarget: '{fn}' hash=0x{h:08X}")
    # find string in ELF
    str_bytes = fn.encode('latin1')
    idx = 0
    while True:
        idx = elf.find(str_bytes, idx)
        if idx == -1: break
        vaddr = 0x100000 + (idx - 0x1000)
        print(f"  String at file offset 0x{idx:08X} (vaddr 0x{vaddr:08X})")
        # Now search references to this vaddr in ELF code
        vaddr_bytes = struct.pack('<I', vaddr)
        code_idx = 0
        while True:
            code_idx = elf.find(vaddr_bytes, code_idx)
            if code_idx == -1: break
            cvaddr = 0x100000 + (code_idx - 0x1000)
            print(f"    Referenced by pointer at vaddr 0x{cvaddr:08X}")
            code_idx += 4
        # Also search MIPS lui/addiu pair
        hi = (vaddr >> 16) + (1 if (vaddr & 0x8000) else 0)
        lo = vaddr & 0xFFFF
        # MIPS lui opcode: 0x3C..hi
        for off in range(0x1000, len(elf) - 4, 4):
            insn = struct.unpack_from('<I', elf, off)[0]
            if (insn >> 16) == (0x3C00 | (insn & 0x1F0000 >> 16)) and (insn & 0xFFFF) == hi:
                cv = 0x100000 + (off - 0x1000)
                # check next 4 instructions
                for delta in [4, 8, 12, 16]:
                    insn2 = struct.unpack_from('<I', elf, off + delta)[0]
                    if (insn2 & 0xFFFF) == lo:
                        print(f"    Referenced by lui/addiu at vaddr 0x{cv:08X}")
        idx += len(str_bytes)
    
    # search hash references
    h_bytes = struct.pack('<I', h)
    idx = 0
    while True:
        idx = elf.find(h_bytes, idx)
        if idx == -1: break
        cvaddr = 0x100000 + (idx - 0x1000)
        print(f"  Hash found at vaddr 0x{cvaddr:08X}")
        idx += 4
