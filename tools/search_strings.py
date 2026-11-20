import os

elf_path = os.path.abspath(r"e:\recompile\ps2\need for speed most wanted\Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57")
elf = open(elf_path, "rb").read()
code_start = 0x1000

for pat in [b"Loading", b"remove", b"MC_Bootup", b"LS_LangSelect", b"LS_EAlogo", b"boot_loading", b"loading_boot", b"BootFlow"]:
    pos = 0
    while True:
        pos = elf.find(pat, pos)
        if pos == -1: break
        vaddr = 0x100000 + (pos - code_start)
        end = elf.find(b"\x00", pos)
        print(f"Pattern {pat.decode()} at 0x{vaddr:08X}: {elf[pos:min(end, pos+100)]}")
        pos += len(pat)
