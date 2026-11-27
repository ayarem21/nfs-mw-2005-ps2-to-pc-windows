import struct

with open(r"Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57", "rb") as f:
    elf = f.read()

e_phoff = struct.unpack_from('<I', elf, 28)[0]
e_phnum = struct.unpack_from('<H', elf, 44)[0]

def vaddr_to_off(vaddr):
    for i in range(e_phnum):
        off = e_phoff + i * 32
        p_type, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_flags, p_align = struct.unpack_from('<8I', elf, off)
        if p_vaddr <= vaddr < p_vaddr + p_filesz:
            return p_offset + (vaddr - p_vaddr)
    return None

vtable_vaddr = 0x004E0F18
off = vaddr_to_off(vtable_vaddr)
print(f"vtable 0x{vtable_vaddr:08X} at file offset 0x{off:X}:")
for i in range(20):
    entry_vaddr = struct.unpack_from('<I', elf, off + i * 4)[0]
    print(f"  [{i}] (+0x{i*4:02X}) = 0x{entry_vaddr:08X}")
