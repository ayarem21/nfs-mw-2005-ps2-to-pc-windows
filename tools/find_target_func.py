import struct

with open(r'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

targets = [0x003173E0, 0x003174F0, 0x00317D10, 0x00317B48]
for target in targets:
    jal = 0x0C000000 | ((target & 0x0FFFFFFC) >> 2)
    jal_bytes = struct.pack('<I', jal)
    idx = 0
    found = False
    while True:
        idx = elf.find(jal_bytes, idx)
        if idx == -1: break
        cv = 0x100000 + (idx - 0x1000)
        print(f"Target 0x{target:08X}: JAL at vaddr 0x{cv:08X}")
        found = True
        idx += 4
    if not found:
        # check lui/addiu
        hi = target >> 16
        lo = target & 0xFFFF
        if lo >= 0x8000:
            hi += 1
        for off in range(0x1000, 0x4B0000, 4):
            insn = struct.unpack_from('<I', elf, off)[0]
            if (insn >> 26) == 0x0F and (insn & 0xFFFF) == (hi & 0xFFFF):
                reg = (insn >> 16) & 0x1F
                cv = 0x100000 + (off - 0x1000)
                for d in range(4, 32, 4):
                    insn2 = struct.unpack_from('<I', elf, off + d)[0]
                    if ((insn2 >> 26) in (0x09, 0x0D)) and ((insn2 >> 21) & 0x1F) == reg and (insn2 & 0xFFFF) == (lo & 0xFFFF):
                        print(f"Target 0x{target:08X}: lui/addiu at vaddr 0x{cv:08X} / 0x{cv+d:08X}")
