import struct

elf_path = 'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57'
with open(elf_path, 'rb') as f:
    elf = f.read()

phoff = struct.unpack('<I', elf[28:32])[0]
phentsize = struct.unpack('<H', elf[42:44])[0]
phnum = struct.unpack('<H', elf[44:46])[0]

def va_to_offset(va):
    for i in range(phnum):
        entry = elf[phoff + i * phentsize : phoff + (i+1) * phentsize]
        p_type, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_flags, p_align = struct.unpack('<IIIIIIII', entry)
        if p_vaddr <= va < p_vaddr + p_filesz:
            return p_offset + (va - p_vaddr)
    return None

def read_str(va):
    off = va_to_offset(va)
    if off is None: return None
    s = []
    while off < len(elf) and elf[off] != 0:
        s.append(chr(elf[off]))
        off += 1
    return "".join(s)

# Check strings referenced in sub_00317B48:
for va in [0x4FE8C8, 0x4FE900, 0x4FE918, 0x4FE898, 0x5AF9C8, 0x5A2380]:
    print(f"0x{va:08X}: {read_str(va)}")
