#!/usr/bin/env python3
"""
Валідатор конфігураційних файлів для NFS Most Wanted PS2 Recompilation.
Перевіряє коректність config/funcmap.csv та config/recomp.template.toml.
"""
from __future__ import annotations

import argparse
import csv
import re
import sys
from pathlib import Path

RAIZ = Path(__file__).resolve().parents[2]
FUNCMAP = RAIZ / "config" / "funcmap.csv"
PLANTILLA = RAIZ / "config" / "recomp.template.toml"
SELECTOR = re.compile(r"^(?P<nombre>[A-Za-z_$][\w$.]*)@0x(?P<dir>[0-9A-Fa-f]{1,8})$")

errores: list[str] = []
avisos: list[str] = []

def validar():
    if not FUNCMAP.exists():
        errores.append(f"Не знайдено файл: {FUNCMAP}")
        return

    with FUNCMAP.open(newline="", encoding="utf-8") as f:
        lector = csv.reader(f)
        cabecera = next(lector, None)
        if cabecera != ["Name", "Start", "End", "Size"]:
            errores.append(f"funcmap.csv: невірна заголовкова стрічка: {cabecera}")
            return

        prev_end = None
        seen_names = set()

        for line_num, fila in enumerate(lector, start=2):
            if len(fila) != 4:
                errores.append(f"funcmap.csv:{line_num}: рядок містить {len(fila)} стовпців замість 4")
                continue
            nombre, ini, fin, tam = fila
            try:
                ini_i = int(ini, 16)
                fin_i = int(fin, 16)
                tam_i = int(tam)
            except ValueError:
                errores.append(f"funcmap.csv:{line_num}: помилка парсингу чисел: {fila}")
                continue

            if fin_i <= ini_i:
                errores.append(f"funcmap.csv:{line_num}: {nombre}: End (0x{fin_i:X}) <= Start (0x{ini_i:X})")
            if fin_i - ini_i != tam_i:
                errores.append(f"funcmap.csv:{line_num}: {nombre}: Size ({tam_i}) != End - Start ({fin_i - ini_i})")
            if nombre in seen_names:
                errores.append(f"funcmap.csv:{line_num}: дублікат назви функції: {nombre}")
            seen_names.add(nombre)

            if prev_end is not None and ini_i < prev_end:
                errores.append(f"funcmap.csv:{line_num}: {nombre} починається на 0x{ini_i:X} раніше кінця попередньої 0x{prev_end:X}")
            prev_end = fin_i

    print(f"funcmap.csv: перевірено {len(seen_names)} функцій.")

    if not PLANTILLA.exists():
        errores.append(f"Не знайдено файл шаблону: {PLANTILLA}")
    else:
        content = PLANTILLA.read_text(encoding="utf-8")
        for tag in ["@ELF@", "@MAP@", "@OUT@"]:
            if tag not in content:
                errores.append(f"recomp.template.toml: відсутній обов'язковий тег {tag}")

def main():
    validar()
    for w in avisos:
        print(f"[УВАГА] {w}")
    for e in errores:
        print(f"[ПОМИЛКА] {e}", file=sys.stderr)

    if errores:
        print(f"Знайдено {len(errores)} помилок.", file=sys.stderr)
        return 1
    print("Конфігурація валідна!")
    return 0

if __name__ == "__main__":
    sys.exit(main())
