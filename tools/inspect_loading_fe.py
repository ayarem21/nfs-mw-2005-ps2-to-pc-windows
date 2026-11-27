import os
import glob

def find_func(func_name):
    for path in glob.glob('nfsport/generado/*.cpp'):
        with open(path, 'r', encoding='utf-8', errors='ignore') as f:
            text = f.read()
            if f'void {func_name}_' in text:
                print(f'=== Found {func_name} in {path} ===')
                idx = text.find(f'void {func_name}_')
                end_idx = text.find('}\n', idx)
                if end_idx != -1:
                    print(text[idx:end_idx+2])
                else:
                    print(text[idx:idx+2500])
                return

find_func('sub_00317AF8')
find_func('sub_00317A58')
find_func('sub_00317A08')
find_func('sub_003179B8')
find_func('sub_00317978')
