import os, glob

log_path = 'e:/recompile/ps2/need for speed most wanted/nfs-mw-pc/logs/ejecutar.log'
if os.path.exists(log_path):
    with open(log_path, 'r', encoding='utf-8', errors='ignore') as f:
        lines = f.readlines()
    print('Total lines in ejecutar.log:', len(lines))
    diag = [l.strip() for l in lines if '[gs:' in l or 'cand-eval' in l or 'dispFbp' in l]
    print('GS diag lines:', len(diag))
    for l in diag[:35]:
        print(l)
    print('...')
    for l in diag[-20:]:
        print(l)
else:
    print('ejecutar.log not found!')
