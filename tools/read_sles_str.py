with open(r"Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57", "rb") as f:
    elf = f.read()

# Load addr of SLES is 0x00100000, file offset = vaddr - 0x00100000 + 0x1000 (standard ELF PHDR)
# Let's verify by checking ELF program headers
import struct
e_phoff = struct.unpack_from('<I', elf, 28)[0]
e_phnum = struct.unpack_from('<H', elf, 44)[0]
print(f"PHOFF: {e_phoff}, PHNUM: {e_phnum}")

def vaddr_to_off(vaddr):
    for i in range(e_phnum):
        off = e_phoff + i * 32
        p_type, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_flags, p_align = struct.unpack_from('<8I', elf, off)
        if p_vaddr <= vaddr < p_vaddr + p_filesz:
            return p_offset + (vaddr - p_vaddr)
    return None

for v in [0x004EDAB0, 0x004DD9D8, 0x004DD990, 0x004E0F18]:
    off = vaddr_to_off(v)
    if off:
        s = elf[off:off+64].split(b'\0')[0]
        print(f"0x{v:08X} (off 0x{off:X}): {s}")
    else:
        print(f"0x{v:08X}: not found in file")
