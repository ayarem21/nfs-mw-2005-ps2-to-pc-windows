import struct

with open('Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

p_offset = 0x1000
p_vaddr = 0x100000

base_va = 0x0056F6D0
file_off = p_offset + (base_va - p_vaddr)
print('Dumping ScreenFactoryData from 0x%08X to 0x0056FA00:' % base_va)
for i in range(0, 0x0056FA00 - base_va, 8):
    str_ptr = struct.unpack_from('<I', elf, file_off + i)[0]
    fn_ptr = struct.unpack_from('<I', elf, file_off + i + 4)[0]
    str_val = ''
    if 0x100000 <= str_ptr < 0x550000:
        str_off = p_offset + (str_ptr - p_vaddr)
        if 0 <= str_off < len(elf):
            chunk = elf[str_off:str_off+48].split(b'\x00')[0]
            if len(chunk) > 0 and all(32 <= b < 127 for b in chunk):
                str_val = chunk.decode('latin1')
    print('  [0x%08X] name=0x%08X ("%s") fn=0x%08X' % (base_va+i, str_ptr, str_val, fn_ptr))
