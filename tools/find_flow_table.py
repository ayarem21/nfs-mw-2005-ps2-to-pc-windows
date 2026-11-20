import struct, os

elf_path = os.path.abspath(r"e:\recompile\ps2\need for speed most wanted\Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57")

with open(elf_path, "rb") as f:
    data = f.read()

# ELF load address is 0x00100000 usually, let's read the program headers
e_phoff = struct.unpack_from("<I", data, 0x1C)[0]
e_phnum = struct.unpack_from("<H", data, 0x2C)[0]
segments = []
for i in range(e_phnum):
    p_offset, p_vaddr, p_paddr, p_filesz, p_memsz = struct.unpack_from("<IIIII", data, e_phoff + i * 32 + 4)
    segments.append((p_offset, p_vaddr, p_filesz))
    print(f"Segment {i}: offset 0x{p_offset:08X}, vaddr 0x{p_vaddr:08X}, filesz 0x{p_filesz:08X}")

def file_offset_to_vaddr(offset):
    for p_offset, p_vaddr, p_filesz in segments:
        if p_offset <= offset < p_offset + p_filesz:
            return p_vaddr + (offset - p_offset)
    return None

def search(tgt, name):
    pos = 0
    while True:
        pos = data.find(tgt, pos)
        if pos == -1:
            break
        vaddr = file_offset_to_vaddr(pos)
        vaddr_str = f"0x{vaddr:08X}" if vaddr else "unknown"
        print(f"{name} found at file offset 0x{pos:08X} (vaddr {vaddr_str})")
        # Print surrounding pointers
        start = max(0, pos - 16)
        end = min(len(data), pos + 32)
        words = [f"0x{struct.unpack_from('<I', data, p)[0]:08X}" for p in range(start, end, 4)]
        print("  surrounding:", " ".join(words))
        pos += 4

search(struct.pack("<I", 0x00317CA0), "0x00317CA0")
search(struct.pack("<I", 0x00317D10), "0x00317D10")
