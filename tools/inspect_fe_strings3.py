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

off = va_to_offset(0x004FE8C0)
print("Bytes around 0x004FE8A0-0x004FE940:")
raw = elf[va_to_offset(0x004FE8A0):va_to_offset(0x004FE940)]
print(raw.replace(b'\x00', b'\\0\n'))
