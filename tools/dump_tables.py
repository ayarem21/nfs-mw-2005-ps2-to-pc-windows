import struct, sys, os

elf_path = os.path.abspath(r"e:\recompile\ps2\need for speed most wanted\Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57")
elf = open(elf_path, "rb").read()
code_start = 0x1000

targets = [int(a, 0) for a in sys.argv[1:]] if len(sys.argv) > 1 else [0x0056F7B0]

for addr in targets:
    off = code_start + (addr - 0x100000)
    print(f"=== Addr 0x{addr:08X} (offset 0x{off:X}) ===")
    if 0 <= off < len(elf):
        # Print first 64 bytes hex & ascii
        chunk = elf[off:off+64]
        print("  Bytes:", chunk.hex())
        end = elf.find(b"\x00", off)
        if end != -1 and end - off < 128:
            print("  String:", elf[off:end])
        # Also print as 32-bit words
        for k in range(0, min(32, len(chunk)), 4):
            val = struct.unpack_from("<I", chunk, k)[0]
            print(f"    +0x{k:02X}: 0x{val:08X}")
