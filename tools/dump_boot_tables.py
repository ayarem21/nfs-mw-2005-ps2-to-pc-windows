import struct

elf_path = r'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57'
with open(elf_path, 'rb') as f:
    elf = f.read()

def dump_range(vaddr_start, count):
    file_off = vaddr_start - 0x00100000 + 0x1000
    for i in range(count):
        addr = vaddr_start + i * 4
        off = file_off + i * 4
        val = struct.unpack_from('<I', elf, off)[0]
        sval = ''
        if 0x00100000 <= val < 0x00100000 + len(elf):
            soff = val - 0x00100000 + 0x1000
            end = elf.find(b'\0', soff)
            if end != -1 and 0 < end - soff < 64:
                try:
                    txt = elf[soff:end].decode('latin1')
                    sval = f' -> "{txt}"'
                except:
                    pass
        print(f'  0x{addr:08X}: 0x{val:08X}{sval}')

print('--- Table around 0x0056E800 ---')
dump_range(0x0056E800, 25)

print('--- Table around 0x0056F740 ---')
dump_range(0x0056F740, 30)
