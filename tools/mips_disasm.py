import sys
import struct
import os

if r"E:\recompile\deps" not in sys.path:
    sys.path.insert(0, r"E:\recompile\deps")

import capstone

# Ensure UTF-8 output
sys.stdout.reconfigure(encoding='utf-8', errors='backslashreplace')

ELF_PATH = r"E:\recompile\ps2\need for speed most wanted\Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57"

def get_elf_offset(vaddr):
    with open(ELF_PATH, "rb") as f:
        hdr = f.read(52)
        phoff, = struct.unpack("<I", hdr[28:32])
        phnum, = struct.unpack("<H", hdr[44:46])
        f.seek(phoff)
        for i in range(phnum):
            p_type, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_flags, p_align = struct.unpack("<8I", f.read(32))
            if p_vaddr <= vaddr < p_vaddr + p_filesz:
                return p_offset + (vaddr - p_vaddr)
    return None

def disasm(vaddr, count=32):
    offset = get_elf_offset(vaddr)
    if offset is None:
        print(f"Address 0x{vaddr:08x} not found in ELF segments")
        return
    with open(ELF_PATH, "rb") as f:
        f.seek(offset)
        code = f.read(count * 4)
    
    md = capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS64 | capstone.CS_MODE_LITTLE_ENDIAN)
    cur = vaddr
    idx = 0
    while idx < count * 4 and idx < len(code):
        chunk = code[idx:idx+4]
        try:
            ins = list(md.disasm(chunk, cur + idx))
            if ins:
                for i in ins:
                    raw = "".join(f"{b:02x}" for b in i.bytes)
                    print(f"0x{i.address:08X}:  {raw}  {i.mnemonic:<8} {i.op_str}")
            else:
                raw = "".join(f"{b:02x}" for b in chunk)
                print(f"0x{cur+idx:08X}:  {raw}  .word    0x{struct.unpack('<I', chunk)[0]:08X}")
        except Exception:
            raw = "".join(f"{b:02x}" for b in chunk)
            print(f"0x{cur+idx:08X}:  {raw}  .word    0x{struct.unpack('<I', chunk)[0]:08X}")
        idx += 4

def read_str(vaddr, length=64):
    offset = get_elf_offset(vaddr)
    if offset is None:
        print(f"Address 0x{vaddr:08x} not found")
        return
    with open(ELF_PATH, "rb") as f:
        f.seek(offset)
        data = f.read(length)
        # null-terminated string
        s = data.split(b'\x00')[0]
        print(f"0x{vaddr:08X}: '{s.decode('latin1', errors='replace')}' ({data[:32].hex()})")

def list_sections():
    with open(ELF_PATH, "rb") as f:
        hdr = f.read(52)
        shoff, = struct.unpack("<I", hdr[32:36])
        shentsize, = struct.unpack("<H", hdr[46:48])
        shnum, = struct.unpack("<H", hdr[48:50])
        shstrndx, = struct.unpack("<H", hdr[50:52])
        f.seek(shoff + shstrndx * shentsize)
        str_hdr = f.read(shentsize)
        stroff, strsz = struct.unpack("<II", str_hdr[16:24])
        f.seek(stroff)
        shstrtab = f.read(strsz)
        for i in range(shnum):
            f.seek(shoff + i * shentsize)
            sh = f.read(shentsize)
            name_idx, s_type, s_flags, s_addr, s_offset, s_size = struct.unpack("<6I", sh[:24])
            name = shstrtab[name_idx:].split(b"\x00")[0].decode()
            if "vu" in name.lower() or "dvp" in name.lower() or "over" in name.lower():
                print(f"{name:20} addr=0x{s_addr:08X} offset=0x{s_offset:08X} size=0x{s_size:08X} ({s_size} bytes)")

def dump_dvp():
    with open(ELF_PATH, "rb") as f:
        f.seek(0x004B09F0)
        data = f.read(332)
        for s in data.split(b"\x00"):
            if s:
                print(s.decode("latin1", errors="replace"))

def search_hex(hex_str):
    pattern = bytes.fromhex(hex_str)
    with open(ELF_PATH, "rb") as f:
        data = f.read()
    idx = 0
    while True:
        idx = data.find(pattern, idx)
        if idx == -1:
            break
        # find virtual address
        vaddr = None
        hdr = data[:52]
        phoff, = struct.unpack("<I", hdr[28:32])
        phnum, = struct.unpack("<H", hdr[44:46])
        for p in range(phnum):
            p_type, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_flags, p_align = struct.unpack("<8I", data[phoff+p*32:phoff+(p+1)*32])
            if p_offset <= idx < p_offset + p_filesz:
                vaddr = p_vaddr + (idx - p_offset)
                break
        print(f"Found {hex_str} at offset 0x{idx:08X} (vaddr 0x{vaddr:08X} if vaddr else 'none')")
        idx += 1

if __name__ == '__main__':
    if len(sys.argv) < 2:
        print("Usage: mips_disasm.py <hex_addr> [count] OR mips_disasm.py -s <hex_addr> OR mips_disasm.py -l OR mips_disasm.py -d OR mips_disasm.py -find <hex_bytes>")
        sys.exit(1)
    if sys.argv[1] == '-find':
        search_hex(sys.argv[2])
    elif sys.argv[1] == '-d':
        dump_dvp()
    elif sys.argv[1] == '-l':
        list_sections()
    elif sys.argv[1] == '-s':
        length = int(sys.argv[3]) if len(sys.argv) > 3 else 64
        read_str(int(sys.argv[2], 16), length)
    else:
        addr = int(sys.argv[1], 16)
        cnt = int(sys.argv[2], 0) if len(sys.argv) > 2 else 32
        disasm(addr, cnt)
