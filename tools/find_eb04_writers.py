import glob

def find_writes_to(addr_hex):
    addr = int(addr_hex, 16)
    print(f"Searching for writes to 0x{addr:08X} in trozos/generado...")
    for path in glob.glob('nfsport/generado/*.cpp'):
        with open(path, 'r', encoding='utf-8', errors='ignore') as f:
            text = f.read()
            if addr_hex.lower() in text.lower() or f"{addr:X}" in text:
                print(f"Found mention in {path}")
                lines = text.split('\n')
                for idx, line in enumerate(lines):
                    if addr_hex.lower() in line.lower() or f"0x{addr:x}" in line.lower() or f"0x{addr:X}" in line:
                        print(f"  L{idx+1}: {line.strip()}")

find_writes_to("0x56EB04")
find_writes_to("0x56EB08")
find_writes_to("0x56EB00")
