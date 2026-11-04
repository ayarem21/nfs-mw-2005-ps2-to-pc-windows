#!/usr/bin/env python3
"""
Аналізатор MIPS R5900 ELF для Need for Speed Most Wanted (PS2, SLES_538.57)
Сканує секції .text та .over (overlay), знаходить JAL таргети, прологи функцій (addiu/daddiu sp)
та вказівники у секціях даних, генеруючи повну карту функцій config/funcmap.csv для PS2Recomp.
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

        f.seek(shoff + shstrndx * shentsize)
        str_sec = struct.unpack("<IIIIIIIIII", f.read(shentsize))
        f.seek(str_sec[4])
        strtab = f.read(str_sec[5])

        sections: dict[str, tuple[int, int, int, int]] = {}
        f.seek(shoff)
        for i in range(shnum):
            sh = struct.unpack("<IIIIIIIIII", f.read(shentsize))
            name = strtab[sh[0]:strtab.find(b"\0", sh[0])].decode("ascii", errors="ignore")
            vaddr, offset, size, sh_flags = sh[3], sh[4], sh[5], sh[2]
            sections[name] = (vaddr, offset, size, sh_flags)

        if ".text" not in sections:
            print("Помилка: секцію .text не знайдено", file=sys.stderr)
            return 1

        text_vaddr, text_offset, text_size, _ = sections[".text"]
        f.seek(text_offset)
        text = f.read(text_size)

        over_vaddr, over_offset, over_size = 0, 0, 0
        over_bytes = b""
        if ".over" in sections:
            over_vaddr, over_offset, over_size, _ = sections[".over"]
            f.seek(over_offset)
            over_bytes = f.read(over_size)

        rodata_bytes = b""
        if ".rodata" in sections:
            _, ro_offset, ro_size, _ = sections[".rodata"]
            f.seek(ro_offset)
            rodata_bytes = f.read(ro_size)

        data_bytes = b""
        if ".data" in sections:
            _, data_offset, data_size, _ = sections[".data"]
            f.seek(data_offset)
            data_bytes = f.read(data_size)

    print(f"Знайдено .text: vaddr={hex(text_vaddr)}, offset={hex(text_offset)}, size={text_size} байт")
    if over_size > 0:
        print(f"Знайдено .over: vaddr={hex(over_vaddr)}, offset={hex(over_offset)}, size={over_size} байт")
    print(f"Точка входу (Entry): {hex(entry)}")

    # 1. Скануємо .text (зберігаємо точний алгоритм для сумісності з існуючими функціями)
    text_end = text_vaddr + text_size
    text_starts: set[int] = {text_vaddr, entry}

    for i in range(0, text_size, 4):
        w = struct.unpack("<I", text[i:i + 4])[0]
        op = w >> 26
        pc = text_vaddr + i

        # JAL target
        if op == 3:
            target = (pc & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            if text_vaddr <= target < text_end:
                text_starts.add(target)
        # Prologue: addiu $sp, $sp, -imm / daddiu $sp, $sp, -imm
        elif (w & 0xFFFF0000) in (0x27BD0000, 0x67BD0000):
            imm = w & 0xFFFF
            if imm & 0x8000:
                text_starts.add(pc)

    sorted_text_starts = sorted(list(text_starts))
    print(f"Ідентифіковано функцій у .text: {len(sorted_text_starts)}")

    # 2. Скануємо .over (overlay модуль функцій двигуна)
    sorted_over_starts: list[int] = []
    if over_size > 0:
        over_end = over_vaddr + over_size
        over_starts: set[int] = {over_vaddr}

        # Pointers in data, rodata, text, over
        for d in [rodata_bytes, data_bytes]:
            for i in range(0, len(d) - 3, 4):
                val = struct.unpack("<I", d[i:i + 4])[0]
                if over_vaddr <= val < over_end and (val % 4 == 0):
                    over_starts.add(val)

        # JAL targets
        for d, base in [(text, text_vaddr), (over_bytes, over_vaddr)]:
            for i in range(0, len(d) - 3, 4):
                w = struct.unpack("<I", d[i:i + 4])[0]
                if (w >> 26) == 3:
                    pc = base + i
                    target = (pc & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
                    if over_vaddr <= target < over_end:
                        over_starts.add(target)

        # Prologues
        for i in range(0, len(over_bytes) - 3, 4):
            w = struct.unpack("<I", over_bytes[i:i + 4])[0]
            pc = over_vaddr + i
            if (w & 0xFFFF0000) in (0x27BD0000, 0x67BD0000):
                imm = w & 0xFFFF
                if imm & 0x8000:
                    if i >= 8:
                        w1 = struct.unpack("<I", over_bytes[i - 8:i - 4])[0]
                        w2 = struct.unpack("<I", over_bytes[i - 4:i])[0]
                        if w1 == 0x3C010080 and w2 == 0x44810800:
                            over_starts.add(pc - 8)
                        else:
                            over_starts.add(pc)
                    else:
                        over_starts.add(pc)

        # Filter delay slots and nop padding
        clean_over_starts: set[int] = set()
        for s in over_starts:
            rel = s - over_vaddr
            w = struct.unpack("<I", over_bytes[rel:rel + 4])[0]
            if w == 0 and s != over_vaddr:
                continue
            if rel >= 4:
                prev_w = struct.unpack("<I", over_bytes[rel - 4:rel])[0]
                op = prev_w >> 26
                funct = prev_w & 0x3F
                if op in (1, 2, 3, 4, 5, 6, 7, 20, 21, 22, 23) or (op == 0 and funct in (8, 9)):
                    continue
            clean_over_starts.add(s)

        sorted_over_starts = sorted(list(clean_over_starts))
        print(f"Ідентифіковано функцій у .over: {len(sorted_over_starts)}")

    output_csv.parent.mkdir(parents=True, exist_ok=True)
    with output_csv.open("w", newline="", encoding="utf-8") as out:
        writer = csv.writer(out)
        writer.writerow(["Name", "Start", "End", "Size"])

        # .text функції
        for idx, s in enumerate(sorted_text_starts):
            e = sorted_text_starts[idx + 1] if idx + 1 < len(sorted_text_starts) else text_end
            if e > s:
                name = "entry" if s == entry else f"sub_{s:08X}"
                size = e - s
                writer.writerow([name, f"0x{s:08X}", f"0x{e:08X}", str(size)])

        # .over функції
        if sorted_over_starts:
            over_end = over_vaddr + over_size
            for idx, s in enumerate(sorted_over_starts):
                e = sorted_over_starts[idx + 1] if idx + 1 < len(sorted_over_starts) else over_end
                if e > s:
                    name = f"sub_{s:08X}"
                    size = e - s
                    writer.writerow([name, f"0x{s:08X}", f"0x{e:08X}", str(size)])

    total_funcs = len(sorted_text_starts) + len(sorted_over_starts)
    print(f"Загалом функцій: {total_funcs}")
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
