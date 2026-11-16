import glob

for p in glob.glob('nfsport/generado/*.cpp'):
    with open(p, 'r', encoding='utf-8', errors='ignore') as f:
        c = f.read()
        if '15c1b8' in c.lower():
            print(p)
