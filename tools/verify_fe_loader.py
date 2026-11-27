import struct

elf_path = 'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57'
with open(elf_path, 'rb') as f:
    elf = f.read()

# 0x004EE8C8 -> lui $reg, 0x004F (or 0x004E) + addiu/ori
# 0x004EE900 -> lui $reg, 0x004F (or 0x004E) + addiu/ori
# In MIPS:
# 0x004EE8C8: 0x004F with -0x1738 (0xE8C8)
# 0x004EE900: 0x004F with -0x1700 (0xE900)
# 0x004EE918: 0x004F with -0x16E8 (0xE918)

# Wait! Look at lines 216, 237, 264, 273 in sub_00317B48 that we just read:
# line 183: lui $s1, 0x4F
# line 216: addiu $s1, $s1, -0x1700  ==> 0x004EE900 = 'FRONTEND\\FRONTB.LZC'!
# line 237: lui $s2, 0x4F
# line 264: addiu $s2, $s2, -0x16E8  ==> 0x004EE918 = 'FRONTEND\\FRONTB.BUN'!
# line 268: lui $a0, 0x4F
# line 273: addiu $a0, $a0, -0x1738  ==> 0x004EE8C8 = 'FRONTEND\\FRONTA.BUN'!

print("MATCH FOUND IN sub_00317B48!")
