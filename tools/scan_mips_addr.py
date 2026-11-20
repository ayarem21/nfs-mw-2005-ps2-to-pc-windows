import struct, os

elf_path = os.path.abspath(r"e:\recompile\ps2\need for speed most wanted\Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57")

with open(elf_path, "rb") as f:
    data = f.read()

code_start = 0x1000
code_size = 0x4ABEDC

targets = {
    0x003174F0: "sub_003174F0",
    0x00317D10: "sub_00317D10",
    0x00317CA0: "sub_00317CA0",
    0x00316020: "sub_00316020",
    0x00316058: "sub_00316058",
}

for offset in range(code_start, code_start + code_size - 40, 4):
    insn = struct.unpack_from("<I", data, offset)[0]
    opcode = (insn >> 26) & 0x3F
    if opcode == 0x0F: # lui
        rt = (insn >> 16) & 0x1F
        imm = insn & 0xFFFF
        if imm in (0x0031, 0x0032):
            vaddr = 0x100000 + (offset - code_start)
            for j in range(1, 10):
                next_insn = struct.unpack_from("<I", data, offset + j * 4)[0]
                next_op = (next_insn >> 26) & 0x3F
                next_rs = (next_insn >> 21) & 0x1F
                next_rt = (next_insn >> 16) & 0x1F
                next_imm = next_insn & 0xFFFF
                if next_imm >= 0x8000:
                    simm = next_imm - 0x10000
                else:
                    simm = next_imm
                
                computed = None
                if next_op == 0x09 and next_rs == rt: # addiu
                    computed = ((imm << 16) + simm) & 0xFFFFFFFF
                elif next_op == 0x0D and next_rs == rt: # ori
                    computed = ((imm << 16) | next_imm) & 0xFFFFFFFF
                
                if computed in targets:
                    next_vaddr = 0x100000 + (offset + j * 4 - code_start)
                    print(f"Match for {targets[computed]} (0x{computed:08X}) at 0x{vaddr:08X} (next at 0x{next_vaddr:08X})")
