import struct

with open('Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57', 'rb') as f:
    elf = f.read()

p_offset = 0x1000
p_vaddr = 0x100000
target = 0x004DD990

print(f"Searching for references to 0x{target:08X} (MC_Bootup.fng)...")
# 1. Direct pointers in data sections
for i in range(0, len(elf) - 4, 4):
    word = struct.unpack_from('<I', elf, i)[0]
    if word == target:
        va = p_vaddr + (i - p_offset)
        print(f"  Direct pointer at 0x{va:08X}")

# 2. lui + addiu/ori in code (.text is up to 0x480000)
regs = [0] * 32
for i in range(0, 0x380000, 4):
    word = struct.unpack_from('<I', elf, p_offset + i)[0]
    op = word >> 26
    rs = (word >> 21) & 0x1F
    rt = (word >> 16) & 0x1F
    imm = word & 0xFFFF
    simm = imm - 0x10000 if imm >= 0x8000 else imm
    if op == 0x0F: # lui
        regs[rt] = (imm << 16)
    elif op == 0x09: # addiu
        addr = (regs[rs] + simm) & 0xFFFFFFFF
        if addr == target:
            va = p_vaddr + i
            print(f"  lui/addiu pair at 0x{va:08X}")
    elif op == 0x0D: # ori
        addr = regs[rs] | imm
        if addr == target:
            va = p_vaddr + i
            print(f"  lui/ori pair at 0x{va:08X}")
