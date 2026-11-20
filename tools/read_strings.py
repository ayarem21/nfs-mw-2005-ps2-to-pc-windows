import sys

with open('Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

def get_str(addr):
    off = addr - 0x100000 + 0x1000
    if 0 <= off < len(elf):
        return elf[off:off+64].split(b'\0')[0].decode('latin1', 'replace')
    return ''

for arg in sys.argv[1:]:
    addr = int(arg, 0)
    print(f'0x{addr:08X}: "{get_str(addr)}"')
