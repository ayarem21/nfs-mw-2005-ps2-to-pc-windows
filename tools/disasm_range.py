import struct, sys, os

elf_path = os.path.abspath(r"e:\recompile\ps2\need for speed most wanted\Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57")

with open(elf_path, "rb") as f:
    data = f.read()

code_start = 0x1000

REGS = [
    "zero", "at", "v0", "v1", "a0", "a1", "a2", "a3",
    "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
    "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7",
    "t8", "t9", "k0", "k1", "gp", "sp", "s8", "ra"
]

def disasm_mips(insn, vaddr):
    op = (insn >> 26) & 0x3F
    rs = (insn >> 21) & 0x1F
    rt = (insn >> 16) & 0x1F
    rd = (insn >> 11) & 0x1F
    shamt = (insn >> 6) & 0x1F
    funct = insn & 0x3F
    imm = insn & 0xFFFF
    simm = imm if imm < 0x8000 else imm - 0x10000
    target = ((vaddr + 4) & 0xF0000000) | ((insn & 0x03FFFFFF) << 2)

    if insn == 0:
        return "nop"
    
    if op == 0x00: # SPECIAL
        if funct == 0x00: return f"sll ${REGS[rd]}, ${REGS[rt]}, {shamt}"
        if funct == 0x02: return f"srl ${REGS[rd]}, ${REGS[rt]}, {shamt}"
        if funct == 0x03: return f"sra ${REGS[rd]}, ${REGS[rt]}, {shamt}"
        if funct == 0x08: return f"jr ${REGS[rs]}"
        if funct == 0x09: return f"jalr ${REGS[rd]}, ${REGS[rs]}"
        if funct == 0x20: return f"add ${REGS[rd]}, ${REGS[rs]}, ${REGS[rt]}"
        if funct == 0x21: return f"addu ${REGS[rd]}, ${REGS[rs]}, ${REGS[rt]}"
        if funct == 0x22: return f"sub ${REGS[rd]}, ${REGS[rs]}, ${REGS[rt]}"
        if funct == 0x23: return f"subu ${REGS[rd]}, ${REGS[rs]}, ${REGS[rt]}"
        if funct == 0x24: return f"and ${REGS[rd]}, ${REGS[rs]}, ${REGS[rt]}"
        if funct == 0x25: return f"or ${REGS[rd]}, ${REGS[rs]}, ${REGS[rt]}"
        if funct == 0x26: return f"xor ${REGS[rd]}, ${REGS[rs]}, ${REGS[rt]}"
        if funct == 0x27: return f"nor ${REGS[rd]}, ${REGS[rs]}, ${REGS[rt]}"
        if funct == 0x2A: return f"slt ${REGS[rd]}, ${REGS[rs]}, ${REGS[rt]}"
        if funct == 0x2B: return f"sltu ${REGS[rd]}, ${REGS[rs]}, ${REGS[rt]}"
        return f"special funct=0x{funct:02X} ${REGS[rd]}, ${REGS[rs]}, ${REGS[rt]}"
    elif op == 0x01: # REGIMM
        branch_tgt = vaddr + 4 + (simm << 2)
        if rt == 0x00: return f"bltz ${REGS[rs]}, 0x{branch_tgt:08X}"
        if rt == 0x01: return f"bgez ${REGS[rs]}, 0x{branch_tgt:08X}"
        return f"regimm rt={rt} 0x{branch_tgt:08X}"
    elif op == 0x02:
        return f"j 0x{target:08X}"
    elif op == 0x03:
        return f"jal 0x{target:08X}"
    elif op == 0x04:
        branch_tgt = vaddr + 4 + (simm << 2)
        if rs == 0 and rt == 0: return f"b 0x{branch_tgt:08X}"
        if rt == 0: return f"beqz ${REGS[rs]}, 0x{branch_tgt:08X}"
        return f"beq ${REGS[rs]}, ${REGS[rt]}, 0x{branch_tgt:08X}"
    elif op == 0x05:
        branch_tgt = vaddr + 4 + (simm << 2)
        if rt == 0: return f"bnez ${REGS[rs]}, 0x{branch_tgt:08X}"
        return f"bne ${REGS[rs]}, ${REGS[rt]}, 0x{branch_tgt:08X}"
    elif op == 0x06:
        branch_tgt = vaddr + 4 + (simm << 2)
        return f"blez ${REGS[rs]}, 0x{branch_tgt:08X}"
    elif op == 0x07:
        branch_tgt = vaddr + 4 + (simm << 2)
        return f"bgtz ${REGS[rs]}, 0x{branch_tgt:08X}"
    elif op == 0x08: return f"addi ${REGS[rt]}, ${REGS[rs]}, {simm}"
    elif op == 0x09: return f"addiu ${REGS[rt]}, ${REGS[rs]}, {simm}"
    elif op == 0x0A: return f"slti ${REGS[rt]}, ${REGS[rs]}, {simm}"
    elif op == 0x0B: return f"sltiu ${REGS[rt]}, ${REGS[rs]}, {simm}"
    elif op == 0x0C: return f"andi ${REGS[rt]}, ${REGS[rs]}, 0x{imm:04X}"
    elif op == 0x0D: return f"ori ${REGS[rt]}, ${REGS[rs]}, 0x{imm:04X}"
    elif op == 0x0E: return f"xori ${REGS[rt]}, ${REGS[rs]}, 0x{imm:04X}"
    elif op == 0x0F: return f"lui ${REGS[rt]}, 0x{imm:04X}"
    elif op == 0x20: return f"lb ${REGS[rt]}, {simm}(${REGS[rs]})"
    elif op == 0x21: return f"lh ${REGS[rt]}, {simm}(${REGS[rs]})"
    elif op == 0x23: return f"lw ${REGS[rt]}, {simm}(${REGS[rs]})"
    elif op == 0x24: return f"lbu ${REGS[rt]}, {simm}(${REGS[rs]})"
    elif op == 0x25: return f"lhu ${REGS[rt]}, {simm}(${REGS[rs]})"
    elif op == 0x27: return f"lwu ${REGS[rt]}, {simm}(${REGS[rs]})"
    elif op == 0x28: return f"sb ${REGS[rt]}, {simm}(${REGS[rs]})"
    elif op == 0x29: return f"sh ${REGS[rt]}, {simm}(${REGS[rs]})"
    elif op == 0x2B: return f"sw ${REGS[rt]}, {simm}(${REGS[rs]})"
    elif op == 0x2F: return f"cache 0x{rt:02X}, {simm}(${REGS[rs]})"
    elif op == 0x37: return f"ld ${REGS[rt]}, {simm}(${REGS[rs]})"
    elif op == 0x3F: return f"sd ${REGS[rt]}, {simm}(${REGS[rs]})"
    return f"op=0x{op:02X} rs={rs} rt={rt} imm=0x{imm:04X}"

def disassemble_range(vaddr_start, vaddr_end):
    print(f"--- Disassembly 0x{vaddr_start:08X} to 0x{vaddr_end:08X} ---")
    for vaddr in range(vaddr_start, vaddr_end, 4):
        offset = code_start + (vaddr - 0x100000)
        insn = struct.unpack_from("<I", data, offset)[0]
        text = disasm_mips(insn, vaddr)
        print(f"0x{vaddr:08X}: {insn:08X}  {text}")

if len(sys.argv) >= 3:
    start = int(sys.argv[1], 0)
    end = int(sys.argv[2], 0)
    disassemble_range(start, end)
else:
    disassemble_range(0x003174E0, 0x00317550)
