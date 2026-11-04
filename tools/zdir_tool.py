#!/usr/bin/env python3
"""
ZDIR / ZZDATA Inspection and Extraction Tool for NFS Most Wanted PS2.
Analyzes EA EAGL archive directory (ZDIR.BIN) and associated chunk data (ZZDATA0..3.BIN).
"""

import os
import sys
import struct
import argparse

def djb2_hash(s: str) -> int:
    """Calculate EA's bStringHash / DJB2 uppercase path hash."""
    h = 0xFFFFFFFF
    # EA normalizes slashes to backslash and converts to uppercase
    normalized = s.upper().replace('/', '\\')
    for c in normalized.encode('latin1'):
        h = (((h << 5) + h) + c) & 0xFFFFFFFF
    return h

def parse_zdir(zdir_path: str):
    """Parse 24-byte entries from ZDIR.BIN."""
    with open(zdir_path, 'rb') as f:
        data = f.read()

    entries = []
    num_entries = len(data) // 24
    for i in range(num_entries):
        h, file_num, local_sec, tot_sec, size, chk = struct.unpack_from('<IIIIII', data, i * 24)
        entries.append({
            'index': i,
            'hash': h,
            'file_number': file_num,
            'local_sector': local_sec,
            'total_sector': tot_sec,
            'size': size,
            'checksum': chk
        })
    return entries

def main():
    parser = argparse.ArgumentParser(description='Inspect and extract NFS MW PS2 ZDIR chunks')
    parser.add_argument('--zdir', default=r'../Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/NFS/ZDIR.BIN', help='Path to ZDIR.BIN')
    parser.add_argument('--find', help='Find entry by filename (e.g. GLOBAL\\GLOBALA.BUN)')
    parser.add_argument('--list', action='store_true', help='List summary of all entries')
    args = parser.parse_args()

    if not os.path.isfile(args.zdir):
        print(f"Error: {args.zdir} not found.")
        sys.exit(1)

    entries = parse_zdir(args.zdir)
    print(f"Parsed {len(entries)} chunk descriptors from {args.zdir}")

    if args.find:
        target_hash = djb2_hash(args.find)
        print(f"Looking for '{args.find}' (hash=0x{target_hash:08X})...")
        found = False
        for e in entries:
            if e['hash'] == target_hash:
                print(f"MATCH: Entry #{e['index']} -> ZZDATA{e['file_number']}.BIN, SectorOffset={e['local_sector']}, Size={e['size']} bytes, Checksum=0x{e['checksum']:08X}")
                found = True
                break
        if not found:
            print("Not found in ZDIR.")

    if args.list:
        by_archive = {}
        for e in entries:
            num = e['file_number']
            by_archive[num] = by_archive.get(num, 0) + 1
        print("Chunks per archive:")
        for k in sorted(by_archive.keys()):
            print(f"  ZZDATA{k}.BIN: {by_archive[k]} chunks")

if __name__ == '__main__':
    main()

