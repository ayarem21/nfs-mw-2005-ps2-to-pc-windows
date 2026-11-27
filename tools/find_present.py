import os

root = 'e:/recompile/ps2/need for speed most wanted/nfsport/PS2Recomp/ps2xRuntime'
for dirpath, dirnames, filenames in os.walk(root):
    for f in filenames:
        if f.endswith(('.cpp', '.h')):
            p = os.path.join(dirpath, f)
            try:
                with open(p, 'r', encoding='utf-8', errors='ignore') as s:
                    c = s.read()
                    if 'PresentFromLocalMemory' in c or 'Present(' in c:
                        print(f"Match in {p}")
            except Exception as e:
                pass
