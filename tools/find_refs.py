import struct, sys, os

elf_path = os.path.abspath(r"e:\recompile\ps2\need for speed most wanted\Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57")
data = open(elf_path, "rb").read()
code_start = 0x1000

target = int(sys.argv[1], 0) if len(sys.argv) > 1 else 0x005747D4
hi = (target >> 16) & 0xFFFF
lo = target & 0xFFFF
# If signed lo < 0
if lo >= 0x8000:
    hi_adjusted = (hi + 1) & 0xFFFF
else:
    hi_adjusted = hi

print(f"Scanning references to 0x{target:08X} (hi=0x{hi:04X}/0x{hi_adjusted:04X}, lo=0x{lo:04X})")

OPCODES = {
    0x20: "lb", 0x21: "lh", 0x23: "lw", 0x24: "lbu", 0x25: "lhu", 0x27: "lwu",
    0x28: "sb", 0x29: "sh", 0x2B: "sw", 0x37: "ld", 0x3F: "sd",
    0x09: "addiu", 0x0D: "ori", 0x31: "lwc1", 0x39: "swc1"
}

ptr_bytes = struct.pack("<I", target)
pos = 0
while True:
    pos = data.find(ptr_bytes, pos)
    if pos == -1: break
    vaddr = 0x100000 + (pos - code_start)
    print(f"  Raw pointer at vaddr 0x{vaddr:08X}")
    pos += 4

for i in range(code_start, len(data)-4, 4):
    insn = struct.unpack_from("<I", data, i)[0]
    imm = insn & 0xFFFF
    if imm == lo:
        vaddr = 0x100000 + (i - code_start)
        op = (insn >> 26) & 0x3F
        rs = (insn >> 21) & 0x1F
        rt = (insn >> 16) & 0x1F
        op_name = OPCODES.get(op, f"op_{op:02X}")
        print(f"  vaddr 0x{vaddr:08X}: {op_name} $r{rt}, 0x{lo:04X}($r{rs}) (insn=0x{insn:08X})")
