#!/usr/bin/env python3
import csv
import struct
from pathlib import Path

def main():
    elf_path = Path("Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57")
    out_inl = Path("nfs-mw-pc/src/container_overrides.h")

    with elf_path.open("rb") as f:
        data = f.read()

    e_shoff, e_flags, e_ehsize, e_phentsize, e_phnum, e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<IIHHHHHH", data, 32)
    str_sec = struct.unpack_from("<10I", data, e_shoff + e_shstrndx * e_shentsize)
    strtab = data[str_sec[4]:str_sec[4] + str_sec[5]]

    sections = {}
    for i in range(e_shnum):
        sh = struct.unpack_from("<10I", data, e_shoff + i * e_shentsize)
        name = strtab[sh[0]:strtab.find(b"\0", sh[0])].decode("ascii", errors="ignore")
        sections[name] = (sh[3], sh[4], sh[5]) # vaddr, offset, size

    text_va, text_off, text_sz = sections[".text"]
    text_end = text_va + text_sz

    grow_pattern = (0x8C820004, 0x24430001, 0x00031842, 0x00431021, 0x0045202B, 0x03E00008, 0x00A4100B)
    noop_pattern = (0x03E00008, 0x00000000)

    all_grows = []
    for i in range(0, text_sz - 32, 4):
        words = struct.unpack_from("<7I", data, text_off + i)
        if words == grow_pattern:
            all_grows.append(text_va + i)

    # Scan data sections for pointers to jr $ra; nop
    data_sections = [".rodata", ".data", ".sdata", ".lit4", ".lit8"]
    referenced_pointers = set()
    for sec_name in data_sections:
        if sec_name in sections:
            s_va, s_off, s_sz = sections[sec_name]
            for i in range(0, s_sz - 4, 4):
                val, = struct.unpack_from("<I", data, s_off + i)
                if text_va <= val < text_end and (val & 3) == 0:
                    referenced_pointers.add(val)

    referenced_noops = []
    for va in sorted(referenced_pointers):
        rel = va - text_va
        words = struct.unpack_from("<2I", data, text_off + rel)
        if words == noop_pattern:
            referenced_noops.append(va)

    print(f"Generating container_overrides.inl: {len(all_grows)} grows, {len(referenced_noops)} noops")

    with out_inl.open("w", encoding="utf-8") as f:
        f.write("// Auto-generated leaf function overrides for Need for Speed: Most Wanted\n")
        f.write("#pragma once\n#include <cstdint>\n\n")
        
        f.write(f"// All EA container Grow functions across .text ({len(all_grows)} total)\n")
        f.write("static const uint32_t s_allContainerGrows[] = {\n")
        for chunk in [all_grows[i:i+8] for i in range(0, len(all_grows), 8)]:
            f.write("    " + ", ".join(f"0x{va:08X}u" for va in chunk) + ",\n")
        f.write("};\n\n")

        f.write(f"// All data-referenced empty virtual callbacks and destructors (jr $ra; nop) ({len(referenced_noops)} total)\n")
        f.write("static const uint32_t s_allReferencedNoops[] = {\n")
        for chunk in [referenced_noops[i:i+8] for i in range(0, len(referenced_noops), 8)]:
            f.write("    " + ", ".join(f"0x{va:08X}u" for va in chunk) + ",\n")
        f.write("};\n")

    print("Successfully written container_overrides.inl")

if __name__ == "__main__":
    main()
