import struct

elf_path = 'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57'
with open(elf_path, 'rb') as f:
    elf = f.read()

# SLES base load address is 0x00100000. In ELF:
# Let's read ELF program headers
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

print("0x004FE898:", read_str(0x004FE898))
print("0x00317A08:", read_str(0x00317A08))

# Let's inspect sub_00317B48
off_b48 = va_to_offset(0x00317B48)
print("Bytes at sub_00317B48 (offset:", off_b48, "):")
for i in range(0, 128, 4):
    va = 0x00317B48 + i
    w = struct.unpack('<I', elf[va_to_offset(va):va_to_offset(va)+4])[0]
    print(f"  0x{va:08X}: 0x{w:08X}")
