#!/usr/bin/env python3
"""
Аналізатор MIPS R5900 ELF для Need for Speed Most Wanted (PS2, SLES_538.57)
Сканує секцію .text, знаходить JAL таргети, прологи функцій (addiu/daddiu sp, sp, -imm)
та генерує карту функцій config/funcmap.csv для PS2Recomp.
"""
from __future__ import annotations

import argparse
import csv
import struct
import sys
from pathlib import Path

def analyze_elf(elf_path: Path, output_csv: Path) -> int:
    if not elf_path.exists():
        print(f"Помилка: ELF файл не знайдено: {elf_path}", file=sys.stderr)
        return 1

    with elf_path.open("rb") as f:
        magic = f.read(4)
        if magic != b"\x7fELF":
            print("Помилка: невірний ELF magic", file=sys.stderr)
            return 1

        f.seek(24)
        entry, phoff, shoff, flags, ehsize, phentsize, phnum, shentsize, shnum, shstrndx = struct.unpack(
            "<IIIIHHHHHH", f.read(28)
        )

        # Знаходимо секцію рядків заголовків
        f.seek(shoff + shstrndx * shentsize)
        str_sec = struct.unpack("<IIIIIIIIII", f.read(shentsize))
        f.seek(str_sec[4])
        strtab = f.read(str_sec[5])

        text_offset = 0
        text_vaddr = 0
        text_size = 0

        # Шукаємо .text
        f.seek(shoff)
        for i in range(shnum):
            sh = struct.unpack("<IIIIIIIIII", f.read(shentsize))
            name = strtab[sh[0]:strtab.find(b"\0", sh[0])].decode("ascii", errors="ignore")
            if name == ".text":
                text_vaddr = sh[3]
                text_offset = sh[4]
                text_size = sh[5]
                break

        if text_size == 0:
            print("Помилка: секцію .text не знайдено", file=sys.stderr)
            return 1

        print(f"Знайдено .text: vaddr={hex(text_vaddr)}, offset={hex(text_offset)}, size={text_size} байт")
        print(f"Точка входу (Entry): {hex(entry)}")

        f.seek(text_offset)
        text = f.read(text_size)

    text_end = text_vaddr + text_size
    starts: set[int] = {text_vaddr, entry}

    for i in range(0, text_size, 4):
        w = struct.unpack("<I", text[i:i + 4])[0]
        op = w >> 26
        pc = text_vaddr + i

        # JAL target
        if op == 3:
            target = (pc & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            if text_vaddr <= target < text_end:
                starts.add(target)
        # Prologue: addiu $sp, $sp, -imm / daddiu $sp, $sp, -imm
        elif (w & 0xFFFF0000) in (0x27BD0000, 0x67BD0000):
            imm = w & 0xFFFF
            if imm & 0x8000:
                starts.add(pc)

    sorted_starts = sorted(list(starts))
    print(f"Ідентифіковано функцій: {len(sorted_starts)}")

    output_csv.parent.mkdir(parents=True, exist_ok=True)
    with output_csv.open("w", newline="", encoding="utf-8") as out:
        writer = csv.writer(out)
        writer.writerow(["Name", "Start", "End", "Size"])

        for idx, s in enumerate(sorted_starts):
            e = sorted_starts[idx + 1] if idx + 1 < len(sorted_starts) else text_end
            if e > s:
                name = "entry" if s == entry else f"sub_{s:08X}"
                size = e - s
                writer.writerow([name, f"0x{s:08X}", f"0x{e:08X}", str(size)])

    print(f"Карту функцій успішно збережено в: {output_csv}")
    return 0

def main() -> int:
    parser = argparse.ArgumentParser(description="MIPS ELF Function Scanner for NFS MW PS2")
    parser.add_argument("--elf", type=Path, default=Path("../Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57"), help="Шлях до SLES_538.57")
    parser.add_argument("--out", type=Path, default=Path("config/funcmap.csv"), help="Шлях до вихідного funcmap.csv")
    args = parser.parse_args()

    return analyze_elf(args.elf, args.out)

if __name__ == "__main__":
    sys.exit(main())
