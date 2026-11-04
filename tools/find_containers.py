#!/usr/bin/env python3
import struct
from pathlib import Path

def main():
    elf_path = Path("Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57")
    with elf_path.open("rb") as f:
        d = f.read()

    off = 0x1000 + (0x495930 - 0x100000)
    for i in range(8):
        w, = struct.unpack_from("<I", d, off + i * 4)
        print(f"{hex(0x495930 + i * 4)}: 0x{w:08X}")

if __name__ == "__main__":
    main()
