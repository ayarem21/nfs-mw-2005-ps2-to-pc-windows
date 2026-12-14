#!/usr/bin/env python3
"""
Automated AOT VU1 microcode compiler for NFS:MW PS2 (P2.2b — Static Pipeline Scheduler).
Reads a 16 KiB VU1 microprogram (e.g. program-1-menu.bin), extracts basic blocks,
statically schedules VF/VI/ACC/Flag/Store latencies inside clean basic blocks,
and emits compact C++ functions into ps2_vu1_aot_menu.inc.
"""

import argparse
import hashlib
import os
import struct
from typing import Dict, List, Optional, Set, Tuple


BRANCH_TOP7 = {
    0x20: "B",
    0x21: "BAL",
    0x24: "JR",
    0x25: "JALR",
    0x28: "IBEQ",
    0x29: "IBNE",
    0x2C: "IBLTZ",
    0x2D: "IBGTZ",
    0x2E: "IBLEZ",
    0x2F: "IBGEZ",
}


def s11(i: int) -> int:
    v = i & 0x7FF
    return v - 0x800 if (v & 0x400) else v


def s15(i: int) -> int:
    raw = (((i >> 21) & 0xF) << 11) | (i & 0x7FF)
    return raw - 0x8000 if (raw & 0x4000) else raw


def s5(i: int) -> int:
    v = (i >> 6) & 0x1F
    return v - 0x20 if (v & 0x10) else v


def lanes_list(mask: int) -> List[int]:
    # component 0=X(8), 1=Y(4), 2=Z(2), 3=W(1)
    return [c for c in range(4) if (mask & (1 << (3 - c))) != 0]


def decode_pair_meta(lo: int, hi: int, pc: int, code_size: int) -> dict:
    i_bit = bool(hi & 0x80000000)
    e_bit = bool(hi & 0x40000000)
    d_bit = bool(hi & 0x10000000)
    t_bit = bool(hi & 0x08000000)

    u_op = hi & 0x3F
    upper_nop = False
    if u_op >= 0x3C:
        quick_spec = (hi & 0x3) | ((hi >> 4) & 0x7C)
        if quick_spec in (0x2F, 0x30):
            upper_nop = True

    lower_nop = i_bit or (lo == 0x00000000) or (lo == 0x8000033C)

    branch_kind = None
    branch_target = None
    if not lower_nop:
        top7 = (lo >> 25) & 0x7F
        if top7 in BRANCH_TOP7:
            branch_kind = BRANCH_TOP7[top7]
            if top7 not in (0x24, 0x25):
                branch_target = (pc + 8 + s11(lo) * 8) & (code_size - 1)

    return {
        "pc": pc,
        "lo": lo,
        "hi": hi,
        "i_bit": i_bit,
        "e_bit": e_bit,
        "d_bit": d_bit,
        "t_bit": t_bit,
        "upper_nop": upper_nop,
        "lower_nop": lower_nop,
        "branch_kind": branch_kind,
        "branch_target": branch_target,
    }


def analyze_cfg(code: bytes, active_end: int) -> Tuple[List[dict], Set[int]]:
    code_size = len(code)
    pairs = []
    for pc in range(0, active_end, 8):
        lo, hi = struct.unpack_from("<II", code, pc)
        pairs.append(decode_pair_meta(lo, hi, pc, code_size))

    block_starts: Set[int] = {0x0000, 0x0020, 0x0048, 0x0090}
    for m in pairs:
        pc = m["pc"]
        if m["branch_kind"] is not None:
            if m["branch_target"] is not None and m["branch_target"] < active_end:
                block_starts.add(m["branch_target"])
            after_delay = pc + 16
            if after_delay < active_end:
                block_starts.add(after_delay)
        if m["e_bit"]:
            after_delay = pc + 16
            if after_delay < active_end:
                block_starts.add(after_delay)

    return pairs, block_starts


def add_recovery_splits(code: bytes, pairs: List[dict], block_starts: Set[int], active_end: int) -> Set[int]:
    """Split around unsupported pairs and repeated XGKICKs without breaking delay pairs."""
    code_size = len(code)
    by_pc = {m["pc"]: m for m in pairs}
    starts = set(block_starts)
    boundaries = sorted(block_starts | {active_end})
    for range_index, begin in enumerate(boundaries[:-1]):
        end = boundaries[range_index + 1]
        block_pairs = [by_pc[pc] for pc in range(begin, end, 8) if pc in by_pc]
        segment_xg = 0
        for index, meta in enumerate(block_pairs):
            pc = meta["pc"]
            upper = {"kind": "nop"} if meta["upper_nop"] else decode_upper_full(meta["hi"])
            if meta["i_bit"] or meta["lower_nop"]:
                lower = {"kind": "nop"}
            else:
                lower = decode_lower_full(meta["lo"], pc, code_size)
            if upper is None or lower is None or meta["d_bit"] or meta["t_bit"]:
                if index > 0 and block_pairs[index - 1]["branch_kind"] is not None:
                    continue
                if pc > begin:
                    starts.add(pc)
                resume = pc + (16 if meta["branch_kind"] is not None else 8)
                if resume < end:
                    starts.add(resume)
                continue
            if lower["kind"] == "XGKICK":
                segment_xg += 1
                if segment_xg > 1:
                    split_index = index - 1 if index > 0 and block_pairs[index - 1]["branch_kind"] is not None else index
                    split_pc = block_pairs[split_index]["pc"]
                    if split_pc > begin:
                        starts.add(split_pc)
                    segment_xg = 1
    return starts


def decode_upper_full(hi: int) -> Optional[dict]:
    """Full static decode for supported upper instructions."""
    op = hi & 0x3F
    dest = (hi >> 21) & 0xF
    ft = (hi >> 16) & 0x1F
    fs = (hi >> 11) & 0x1F
    fd = (hi >> 6) & 0x1F

    reads_vf: List[Tuple[int, int]] = []
    reads_acc = 0
    reads_q = False
    writes_fmac_flags = False

    def add_vf_r(reg: int, mask: int):
        if reg != 0 and mask != 0:
            reads_vf.append((reg, mask))

    if op <= 0x2F:
        add_vf_r(fs, dest)
        if op <= 0x1B:
            add_vf_r(ft, 1 << (3 - (op & 3)))
        elif op >= 0x28:
            if op == 0x2E:
                return None  # OPMSUB
            add_vf_r(ft, dest)
        if op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x21, 0x23, 0x25, 0x27, 0x29, 0x2D):
            reads_acc = dest
        if op in (0x1C, 0x20, 0x21, 0x24, 0x25):
            reads_q = True
        writes_fmac_flags = op not in (0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x1D, 0x1F, 0x2B, 0x2F)
        return {
            "kind": "upper_std",
            "op": op,
            "dest": dest,
            "fs": fs,
            "ft": ft,
            "fd": fd,
            "reads_vf": reads_vf,
            "reads_acc": reads_acc,
            "reads_q": reads_q,
            "write_vf": (fd, dest),
            "write_acc": 0,
            "writes_flags": writes_fmac_flags,
        }

    if op >= 0x3C:
        sp = (hi & 0x3) | ((hi >> 4) & 0x7C)
        if sp in (0x2F, 0x30):
            return {"kind": "nop"}
        if sp == 0x1F:  # CLIP
            add_vf_r(fs, 0xE)
            add_vf_r(ft, 0x1)
            return {
                "kind": "CLIP",
                "fs": fs,
                "ft": ft,
                "reads_vf": reads_vf,
                "reads_acc": 0,
                "reads_q": False,
                "write_vf": (0, 0),
                "write_acc": 0,
                "writes_flags": False,
                "writes_clip": True,
            }
        if sp <= 0x0F or (0x18 <= sp <= 0x1C) or sp == 0x1E or (0x20 <= sp <= 0x2A) or (0x2C <= sp <= 0x2D):
            add_vf_r(fs, dest)
            if sp <= 0x1B:
                add_vf_r(ft, 1 << (3 - (sp & 3)))
            elif sp >= 0x28:
                add_vf_r(ft, dest)
            if (0x08 <= sp <= 0x0F) or sp in (0x21, 0x23, 0x25, 0x27, 0x29, 0x2D):
                reads_acc = dest
            if sp in (0x1C, 0x20, 0x21, 0x24, 0x25):
                reads_q = True
            return {
                "kind": "upper_acc",
                "sp": sp,
                "dest": dest,
                "fs": fs,
                "ft": ft,
                "reads_vf": reads_vf,
                "reads_acc": reads_acc,
                "reads_q": reads_q,
                "write_vf": (0, 0),
                "write_acc": dest,
                "writes_flags": True,
            }
        if 0x10 <= sp <= 0x17 or sp == 0x1D:
            add_vf_r(fs, dest)
            return {
                "kind": "upper_conv",
                "sp": sp,
                "dest": dest,
                "fs": fs,
                "ft": ft,
                "reads_vf": reads_vf,
                "reads_acc": 0,
                "reads_q": False,
                "write_vf": (ft, dest),
                "write_acc": 0,
                "writes_flags": False,
            }
    return None


def decode_lower_full(lo: int, pc: int, code_size: int) -> Optional[dict]:
    """Full static decode for supported lower instructions."""
    if lo == 0x00000000 or lo == 0x8000033C:
        return {"kind": "nop"}
    op_hi = (lo >> 25) & 0x7F
    dest = (lo >> 21) & 0xF
    ft = (lo >> 16) & 0x1F
    fs = (lo >> 11) & 0x1F
    vit = (lo >> 16) & 0xF
    vis = (lo >> 11) & 0xF
    vid = (lo >> 6) & 0xF
    imm11 = s11(lo)

    reads_vf: List[Tuple[int, int]] = []
    reads_vi: List[int] = []
    reads_flags = False
    delays_branch = False
    is_branch = False
    write_vf = (0, 0)
    write_vi = 0

    if op_hi == 0x00:  # LQ
        if vis != 0: reads_vi.append(vis)
        write_vf = (ft, dest)
        return {"kind": "LQ", "ft": ft, "vis": vis, "dest": dest, "imm11": imm11,
                "reads_vf": reads_vf, "reads_vi": reads_vi, "reads_flags": False, "delays_branch": False,
                "is_branch": False, "write_vf": write_vf, "write_vi": 0}
    if op_hi == 0x01:  # SQ
        if vit != 0: reads_vi.append(vit)
        if fs != 0 and dest != 0: reads_vf.append((fs, dest))
        return {"kind": "SQ", "fs": fs, "vit": vit, "dest": dest, "imm11": imm11,
                "reads_vf": reads_vf, "reads_vi": reads_vi, "reads_flags": False, "delays_branch": False,
                "is_branch": False, "write_vf": (0, 0), "write_vi": 0}
    if op_hi == 0x04:  # ILW
        if vis != 0: reads_vi.append(vis)
        return {"kind": "ILW", "vit": vit, "vis": vis, "dest": dest, "imm11": imm11,
                "reads_vf": [], "reads_vi": reads_vi, "reads_flags": False, "delays_branch": False,
                "is_branch": False, "write_vf": (0, 0), "write_vi": vit, "vi_latency": 4}
    if op_hi == 0x05:  # ISW
        if vis != 0: reads_vi.append(vis)
        if vit != 0: reads_vi.append(vit)
        return {"kind": "ISW", "vit": vit, "vis": vis, "dest": dest, "imm11": imm11,
                "reads_vf": [], "reads_vi": reads_vi, "reads_flags": False, "delays_branch": False,
                "is_branch": False, "write_vf": (0, 0), "write_vi": 0}
    if op_hi in (0x08, 0x09):  # IADDIU / ISUBIU
        if vis != 0: reads_vi.append(vis)
        return {"kind": "IADDIU" if op_hi == 0x08 else "ISUBIU", "vit": vit, "vis": vis, "imm15": s15(lo),
                "reads_vf": [], "reads_vi": reads_vi, "reads_flags": False, "delays_branch": True,
                "is_branch": False, "write_vf": (0, 0), "write_vi": vit}
    if op_hi in (0x10, 0x12, 0x13):  # FCEQ / FCAND / FCOR
        return {"kind": {0x10: "FCEQ", 0x12: "FCAND", 0x13: "FCOR"}[op_hi], "imm24": lo & 0xFFFFFF,
                "reads_vf": [], "reads_vi": [], "reads_flags": True, "delays_branch": False,
                "is_branch": False, "write_vf": (0, 0), "write_vi": 1}
    if op_hi == 0x11:  # FCSET
        return {"kind": "FCSET", "imm24": lo & 0xFFFFFF,
                "reads_vf": [], "reads_vi": [], "reads_flags": False, "delays_branch": False,
                "is_branch": False, "write_vf": (0, 0), "write_vi": 0, "writes_clip": True}
    if op_hi == 0x1C:  # FCGET
        return {"kind": "FCGET", "vit": vit,
                "reads_vf": [], "reads_vi": [], "reads_flags": True, "delays_branch": False,
                "is_branch": False, "write_vf": (0, 0), "write_vi": vit}
    if op_hi in (0x14, 0x16, 0x17):  # FSEQ / FSAND / FSOR
        return {"kind": {0x14: "FSEQ", 0x16: "FSAND", 0x17: "FSOR"}[op_hi], "vit": vit, "imm12": lo & 0xFFF,
                "reads_vf": [], "reads_vi": [], "reads_flags": True, "delays_branch": False,
                "is_branch": False, "write_vf": (0, 0), "write_vi": vit}
    if op_hi in (0x18, 0x1A, 0x1B):  # FMEQ / FMAND / FMOR
        if vis != 0: reads_vi.append(vis)
        return {"kind": {0x18: "FMEQ", 0x1A: "FMAND", 0x1B: "FMOR"}[op_hi], "vit": vit, "vis": vis,
                "reads_vf": [], "reads_vi": reads_vi, "reads_flags": True, "delays_branch": False,
                "is_branch": False, "write_vf": (0, 0), "write_vi": vit}
    if op_hi in (0x20, 0x21, 0x24, 0x25, 0x28, 0x29, 0x2C, 0x2D, 0x2E, 0x2F):
        if op_hi in (0x24, 0x25, 0x28, 0x29, 0x2C, 0x2D, 0x2E, 0x2F) and vis != 0:
            reads_vi.append(vis)
        if op_hi in (0x28, 0x29) and vit != 0:
            reads_vi.append(vit)
        if op_hi in (0x21, 0x25):
            write_vi = vit
        target = (pc + 8 + imm11 * 8) & (code_size - 1)
        return {"kind": BRANCH_TOP7[op_hi], "op_hi": op_hi, "vit": vit, "vis": vis, "target": target,
                "reads_vf": [], "reads_vi": reads_vi, "reads_flags": False, "delays_branch": False,
                "is_branch": True, "write_vf": (0, 0), "write_vi": write_vi}
    if op_hi == 0x40:
        fn = lo & 0x3F
        if fn in (0x30, 0x31, 0x34, 0x35):  # IADD / ISUB / IAND / IOR
            if vis != 0: reads_vi.append(vis)
            if vit != 0: reads_vi.append(vit)
            return {"kind": {0x30: "IADD", 0x31: "ISUB", 0x34: "IAND", 0x35: "IOR"}[fn],
                    "vid": vid, "vis": vis, "vit": vit,
                    "reads_vf": [], "reads_vi": reads_vi, "reads_flags": False, "delays_branch": True,
                    "is_branch": False, "write_vf": (0, 0), "write_vi": vid}
        if fn == 0x32:  # IADDI
            if vis != 0: reads_vi.append(vis)
            return {"kind": "IADDI", "vit": vit, "vis": vis, "imm5": s5(lo),
                    "reads_vf": [], "reads_vi": reads_vi, "reads_flags": False, "delays_branch": True,
                    "is_branch": False, "write_vf": (0, 0), "write_vi": vit}
        if fn >= 0x3C:
            sp = (lo & 0x3) | ((lo >> 4) & 0x7C)
            if sp == 0x30:  # MOVE
                if fs != 0 and dest != 0: reads_vf.append((fs, dest))
                return {"kind": "MOVE", "ft": ft, "fs": fs, "dest": dest,
                        "reads_vf": reads_vf, "reads_vi": [], "reads_flags": False, "delays_branch": False,
                        "is_branch": False, "write_vf": (ft, dest), "write_vi": 0}
            if sp == 0x31:  # MR32
                if fs != 0: reads_vf.append((fs, 0xF))
                return {"kind": "MR32", "ft": ft, "fs": fs, "dest": dest,
                        "reads_vf": reads_vf, "reads_vi": [], "reads_flags": False, "delays_branch": False,
                        "is_branch": False, "write_vf": (ft, dest), "write_vi": 0}
            if sp in (0x34, 0x36):  # LQI / LQD
                if vis != 0: reads_vi.append(vis)
                return {"kind": "LQI" if sp == 0x34 else "LQD", "ft": ft, "vis": vis, "dest": dest,
                        "reads_vf": [], "reads_vi": reads_vi, "reads_flags": False, "delays_branch": True,
                        "is_branch": False, "write_vf": (ft, dest), "write_vi": vis}
            if sp in (0x35, 0x37):  # SQI / SQD
                if vit != 0: reads_vi.append(vit)
                if fs != 0 and dest != 0: reads_vf.append((fs, dest))
                return {"kind": "SQI" if sp == 0x35 else "SQD", "fs": fs, "vit": vit, "dest": dest,
                        "reads_vf": reads_vf, "reads_vi": reads_vi, "reads_flags": False, "delays_branch": True,
                        "is_branch": False, "write_vf": (0, 0), "write_vi": vit}
            if sp in (0x38, 0x39, 0x3A):  # DIV / SQRT / RSQRT
                fsf = (lo >> 21) & 0x3
                ftf = (lo >> 23) & 0x3
                if sp in (0x38, 0x3A) and fs != 0:
                    reads_vf.append((fs, 1 << (3 - fsf)))
                if ft != 0:
                    reads_vf.append((ft, 1 << (3 - ftf)))
                return {"kind": {0x38: "DIV", 0x39: "SQRT", 0x3A: "RSQRT"}[sp],
                        "fs": fs, "ft": ft, "fsf": fsf, "ftf": ftf,
                        "reads_vf": reads_vf, "reads_vi": [], "reads_flags": False, "delays_branch": False,
                        "is_branch": False, "write_vf": (0, 0), "write_vi": 0,
                        "uses_fdiv": True, "fdiv_lat": 13 if sp == 0x3A else 7}
            if sp == 0x3B:  # WAITQ
                return {"kind": "WAITQ", "reads_vf": [], "reads_vi": [], "reads_flags": False,
                        "delays_branch": False, "is_branch": False, "write_vf": (0, 0), "write_vi": 0,
                        "wait_q": True}
            if sp == 0x3C:  # MTIR
                fsf = (lo >> 21) & 0x3
                if fs != 0: reads_vf.append((fs, 1 << (3 - fsf)))
                return {"kind": "MTIR", "vit": vit, "fs": fs, "fsf": fsf,
                        "reads_vf": reads_vf, "reads_vi": [], "reads_flags": False, "delays_branch": False,
                        "is_branch": False, "write_vf": (0, 0), "write_vi": vit}
            if sp == 0x3D:  # MFIR
                if vis != 0: reads_vi.append(vis)
                return {"kind": "MFIR", "ft": ft, "vis": vis, "dest": dest,
                        "reads_vf": [], "reads_vi": reads_vi, "reads_flags": False, "delays_branch": False,
                        "is_branch": False, "write_vf": (ft, dest), "write_vi": 0}
            if sp == 0x3E:  # ILWR
                if vis != 0: reads_vi.append(vis)
                return {"kind": "ILWR", "vit": vit, "vis": vis, "dest": dest,
                        "reads_vf": [], "reads_vi": reads_vi, "reads_flags": False, "delays_branch": False,
                        "is_branch": False, "write_vf": (0, 0), "write_vi": vit, "vi_latency": 4}
            if sp == 0x3F:  # ISWR
                if vis != 0: reads_vi.append(vis)
                if vit != 0: reads_vi.append(vit)
                return {"kind": "ISWR", "vit": vit, "vis": vis, "dest": dest,
                        "reads_vf": [], "reads_vi": reads_vi, "reads_flags": False, "delays_branch": False,
                        "is_branch": False, "write_vf": (0, 0), "write_vi": 0}
            if sp == 0x64:  # MFP
                return {"kind": "MFP", "ft": ft, "dest": dest, "reads_p": True,
                        "reads_vf": [], "reads_vi": [], "reads_flags": False, "delays_branch": False,
                        "is_branch": False, "write_vf": (ft, dest), "write_vi": 0}
            if sp == 0x73:  # ERLENG
                if fs != 0: reads_vf.append((fs, 0xE))
                return {"kind": "ERLENG", "fs": fs, "reads_vf": reads_vf, "reads_vi": [],
                        "reads_flags": False, "delays_branch": False, "is_branch": False,
                        "write_vf": (0, 0), "write_vi": 0, "uses_efu": True, "efu_latency": 24}
            if sp in (0x40, 0x41):  # RNEXT / RGET
                return {"kind": "RNEXT" if sp == 0x40 else "RGET", "ft": ft, "dest": dest,
                        "reads_vf": [], "reads_vi": [], "reads_flags": False, "delays_branch": False,
                        "is_branch": False, "write_vf": (ft, dest), "write_vi": 0}
            if sp in (0x42, 0x43):  # RINIT / RXOR
                comp = (lo >> 21) & 3
                if fs != 0: reads_vf.append((fs, 1 << (3 - comp)))
                return {"kind": "RINIT" if sp == 0x42 else "RXOR", "fs": fs, "comp": comp,
                        "reads_vf": reads_vf, "reads_vi": [], "reads_flags": False, "delays_branch": False,
                        "is_branch": False, "write_vf": (0, 0), "write_vi": 0}
            if sp in (0x68, 0x69):  # XTOP / XITOP
                return {"kind": "XTOP" if sp == 0x68 else "XITOP", "vit": vit,
                        "reads_vf": [], "reads_vi": [], "reads_flags": False, "delays_branch": False,
                        "is_branch": False, "write_vf": (0, 0), "write_vi": vit}
            if sp == 0x6C:  # XGKICK
                if vis != 0: reads_vi.append(vis)
                return {"kind": "XGKICK", "vis": vis,
                        "reads_vf": [], "reads_vi": reads_vi, "reads_flags": False, "delays_branch": False,
                        "is_branch": False, "write_vf": (0, 0), "write_vi": 0}
    return None


def emit_static_block_fn(b_start: int, blk: List[dict], code_size: int) -> Optional[Tuple[str, List[str], int]]:
    """
    Attempts to compile a clean basic block with a static pipeline schedule (zero
    queueVfWrite/commitReadyPipelines/calculatePairReadyCycle inside the block).
    Returns (fn_name, fn_lines, max_cycles) or None if block contains unsupported ops.
    """
    decoded_pairs = []
    for m in blk:
        u = {"kind": "nop", "reads_vf": [], "reads_acc": 0, "reads_q": False, "write_vf": (0, 0), "write_acc": 0, "writes_flags": False} if m["upper_nop"] else decode_upper_full(m["hi"])
        if u is None:
            return None
        if m["i_bit"]:
            l = {"kind": "ibit", "reads_vf": [], "reads_vi": [], "reads_flags": False, "delays_branch": False, "is_branch": False, "write_vf": (0, 0), "write_vi": 0}
        elif m["lower_nop"]:
            l = {"kind": "nop", "reads_vf": [], "reads_vi": [], "reads_flags": False, "delays_branch": False, "is_branch": False, "write_vf": (0, 0), "write_vi": 0}
        else:
            l = decode_lower_full(m["lo"], m["pc"], code_size)
            if l is None:
                return None
        if m["d_bit"] or m["t_bit"]:
            return None
        decoded_pairs.append((m, u, l))
    if sum(1 for _, _, l in decoded_pairs if l["kind"] == "XGKICK") > 1:
        return None

    # Static pipeline simulation
    t = 0
    xg_t = 0
    vf_ready = [[0] * 4 for _ in range(32)]
    vi_ready = [0] * 16
    flag_ready = 0
    q_ready = 0
    # Pending queues: (ready_t, kind, payload...)
    pending_vf: List[Tuple[int, str, int, int]] = []   # (ready_t, var, reg, lanes)
    pending_vi: List[Tuple[int, str, int]] = []        # (ready_t, var, reg)
    pending_flags: List[Tuple[int, str]] = []          # (ready_t, var_prefix)
    pending_clip: List[Tuple[int, str]] = []           # (ready_t, var)
    pending_q: Optional[Tuple[int, str, str]] = None   # (ready_t, val_var, di_var)
    pending_p: List[Tuple[int, str]] = []              # (ready_t, val_var)
    efu_resource_ready = 0
    had_efu = False

    body: List[str] = []
    any_reads_flags = any(l["reads_flags"] for _, _, l in decoded_pairs)
    last_flag_idx = -1
    for _i, (_, _u, _) in enumerate(decoded_pairs):
        if _u["writes_flags"]:
            last_flag_idx = _i
    for idx, (m, u, l) in enumerate(decoded_pairs):
        # 1. Compute stall cycles needed before pair `idx`
        req_t = t
        for r, mask in u["reads_vf"] + l["reads_vf"]:
            if r != 0:
                for c in lanes_list(mask):
                    if vf_ready[r][c] > req_t:
                        req_t = vf_ready[r][c]
        for r in l["reads_vi"]:
            if r != 0 and vi_ready[r] > req_t:
                req_t = vi_ready[r]
        if l.get("uses_fdiv") or l.get("wait_q"):
            if q_ready > req_t:
                req_t = q_ready
        if l.get("uses_efu") and efu_resource_ready > req_t:
            req_t = efu_resource_ready
        t = req_t

        # 2. Commit all pending VF / VI / Flags / Clip / Q writes ready at <= t
        still_vf = []
        for rt, var, reg, lanes in pending_vf:
            if rt <= t:
                for c in lanes_list(lanes):
                    body.append(f"    m_state.vf[{reg}][{c}] = {var}[{c}];")
            else:
                still_vf.append((rt, var, reg, lanes))
        pending_vf = still_vf

        still_vi = []
        for rt, var, reg in pending_vi:
            if rt <= t:
                body.append(f"    m_state.vi[{reg}] = {var};")
            else:
                still_vi.append((rt, var, reg))
        pending_vi = still_vi

        still_flags = []
        for rt, fp in pending_flags:
            if rt <= t:
                body.append(f"    commitStaticFlags(m_state, {fp}_mac, {fp}_st, {fp}_ex);")
            else:
                still_flags.append((rt, fp))
        pending_flags = still_flags

        still_clip = []
        for rt, cv in pending_clip:
            if rt <= t:
                body.append(f"    m_state.clip = {cv};")
            else:
                still_clip.append((rt, cv))
        pending_clip = still_clip

        if pending_q is not None and pending_q[0] <= t:
            _, qv, qdi = pending_q
            body.append(f"    m_state.q = {qv}; m_state.status = (m_state.status & 0xFCFu) | {qdi} | ({qdi} << 6);")
            pending_q = None

        still_p = []
        for rt, pvar in pending_p:
            if rt <= t:
                body.append(f"    m_state.p = {pvar};")
            else:
                still_p.append((rt, pvar))
        pending_p = still_p
        if l.get("uses_efu") and pending_p:
            # Refuse overlapping EFU results until this scheduler models the
            # interpreter's multi-entry P pipeline and issue ordering exactly.
            return None

        # 3. Execute upper & lower into local temporaries (reading committed m_state)
        u_reg, u_lanes = u["write_vf"]
        l_reg, l_lanes = l["write_vf"]
        has_u_vf = (u_reg != 0 and u_lanes != 0)
        has_l_vf = (l_reg != 0 and l_lanes != 0)
        eff_l_lanes = l_lanes & (~u_lanes if (has_u_vf and l_reg == u_reg) else 0xF)
        has_eff_l_vf = (l_reg != 0 and eff_l_lanes != 0)

        if has_u_vf:
            body.append(f"    float uvf_{idx}[4]{{}};")
        if u["write_acc"] != 0:
            body.append(f"    float uacc_{idx}[4]{{}};")
        emit_u_flags = bool(u["writes_flags"]) and (any_reads_flags or idx == last_flag_idx)
        if emit_u_flags:
            body.append(f"    uint32_t uf_{idx}_mac = 0u, uf_{idx}_st = 0u, uf_{idx}_ex = 0u;")

        # Emit upper op
        uk = u["kind"]
        if uk == "upper_std":
            dst_var = f"uvf_{idx}"
            op = u["op"]
            dest = u["dest"]
            fs = u["fs"]
            ft = u["ft"]
            flag_args = f"uf_{idx}_mac, uf_{idx}_st, uf_{idx}_ex"
            bc_fn = "aotFmacBcRaw" if emit_u_flags else "aotFmacBcFast"
            vec_fn = "aotFmacVecRaw" if emit_u_flags else "aotFmacVecFast"
            bc_tail = f", {flag_args}" if emit_u_flags else ""
            if op <= 0x1B:
                bc = op & 3
                if op <= 0x03: body.append(f"    {bc_fn}(self, {dest}u, false, 1, false, {dst_var}, m_state.vf[{fs}], m_state.vf[{ft}][{bc}]{bc_tail});")
                elif op <= 0x07: body.append(f"    {bc_fn}(self, {dest}u, false, -1, false, {dst_var}, m_state.vf[{fs}], m_state.vf[{ft}][{bc}]{bc_tail});")
                elif op <= 0x0B: body.append(f"    {bc_fn}(self, {dest}u, true, 1, true, {dst_var}, m_state.vf[{fs}], m_state.vf[{ft}][{bc}]{bc_tail});")
                elif op <= 0x0F: body.append(f"    {bc_fn}(self, {dest}u, true, -1, true, {dst_var}, m_state.vf[{fs}], m_state.vf[{ft}][{bc}]{bc_tail});")
                elif op <= 0x13: body.append(f"    aotMaxBc({dest}u, {dst_var}, m_state.vf[{fs}], m_state.vf[{ft}][{bc}]);")
                elif op <= 0x17: body.append(f"    aotMiniBc({dest}u, {dst_var}, m_state.vf[{fs}], m_state.vf[{ft}][{bc}]);")
                else: body.append(f"    {bc_fn}(self, {dest}u, false, 1, true, {dst_var}, m_state.vf[{fs}], m_state.vf[{ft}][{bc}]{bc_tail});")
            elif op in (0x1C, 0x1E, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27):
                sc_expr = "m_state.q" if op in (0x1C, 0x20, 0x21, 0x24, 0x25) else "m_state.i"
                has_acc = "true" if op in (0x21, 0x23, 0x25, 0x27) else "false"
                sign_b = "-1" if op in (0x24, 0x25, 0x26, 0x27) else "1"
                is_mul = "true" if op in (0x1C, 0x1E, 0x21, 0x23, 0x25, 0x27) else "false"
                body.append(f"    {bc_fn}(self, {dest}u, {has_acc}, {sign_b}, {is_mul}, {dst_var}, m_state.vf[{fs}], {sc_expr}{bc_tail});")
            elif op == 0x1D:
                body.append(f"    aotMaxBc({dest}u, {dst_var}, m_state.vf[{fs}], m_state.i);")
            elif op == 0x1F:
                body.append(f"    aotMiniBc({dest}u, {dst_var}, m_state.vf[{fs}], m_state.i);")
            elif op == 0x2B:
                body.append(f"    aotMaxVec({dest}u, {dst_var}, m_state.vf[{fs}], m_state.vf[{ft}]);")
            elif op == 0x2F:
                body.append(f"    aotMiniVec({dest}u, {dst_var}, m_state.vf[{fs}], m_state.vf[{ft}]);")
            else:
                has_acc = "true" if op in (0x29, 0x2D) else "false"
                sign_b = "-1" if op in (0x2C, 0x2D) else "1"
                is_mul = "true" if op in (0x29, 0x2A, 0x2D) else "false"
                body.append(f"    {vec_fn}(self, {dest}u, {has_acc}, {sign_b}, {is_mul}, {dst_var}, m_state.vf[{fs}], m_state.vf[{ft}]{bc_tail});")
        elif uk == "upper_acc":
            dst_var = f"uacc_{idx}"
            sp = u["sp"]
            dest = u["dest"]
            fs = u["fs"]
            ft = u["ft"]
            flag_args = f"uf_{idx}_mac, uf_{idx}_st, uf_{idx}_ex"
            bc_fn = "aotFmacBcRaw" if emit_u_flags else "aotFmacBcFast"
            vec_fn = "aotFmacVecRaw" if emit_u_flags else "aotFmacVecFast"
            bc_tail = f", {flag_args}" if emit_u_flags else ""
            if sp <= 0x1B:
                bc = sp & 3
                has_acc = "true" if (0x08 <= sp <= 0x0F) else "false"
                sign_b = "-1" if (0x04 <= sp <= 0x07 or 0x0C <= sp <= 0x0F) else "1"
                is_mul = "true" if (0x08 <= sp <= 0x0F or 0x18 <= sp <= 0x1B) else "false"
                body.append(f"    {bc_fn}(self, {dest}u, {has_acc}, {sign_b}, {is_mul}, {dst_var}, m_state.vf[{fs}], m_state.vf[{ft}][{bc}]{bc_tail});")
            elif sp in (0x1C, 0x1E, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27):
                sc_expr = "m_state.q" if sp in (0x1C, 0x20, 0x21, 0x24, 0x25) else "m_state.i"
                has_acc = "true" if sp in (0x21, 0x23, 0x25, 0x27) else "false"
                sign_b = "-1" if sp in (0x24, 0x25, 0x26, 0x27) else "1"
                is_mul = "true" if sp in (0x1C, 0x1E, 0x21, 0x23, 0x25, 0x27) else "false"
                body.append(f"    {bc_fn}(self, {dest}u, {has_acc}, {sign_b}, {is_mul}, {dst_var}, m_state.vf[{fs}], {sc_expr}{bc_tail});")
            else:
                has_acc = "true" if sp in (0x29, 0x2D) else "false"
                sign_b = "-1" if sp in (0x2C, 0x2D) else "1"
                is_mul = "true" if sp in (0x29, 0x2A, 0x2D) else "false"
                body.append(f"    {vec_fn}(self, {dest}u, {has_acc}, {sign_b}, {is_mul}, {dst_var}, m_state.vf[{fs}], m_state.vf[{ft}]{bc_tail});")
        elif uk == "upper_conv":
            sp = u["sp"]
            dest = u["dest"]
            fs = u["fs"]
            dst_var = f"uvf_{idx}"
            if sp in (0x10, 0x11, 0x12, 0x13):
                scales = {0x10: "1.0f", 0x11: "16.0f", 0x12: "4096.0f", 0x13: "32768.0f"}
                body.append(f"    aotItof({dest}u, {dst_var}, m_state.vf[{fs}], {scales[sp]});")
            elif sp in (0x14, 0x15, 0x16, 0x17):
                scales = {0x14: "1.0f", 0x15: "16.0f", 0x16: "4096.0f", 0x17: "32768.0f"}
                body.append(f"    aotFtoi({dest}u, {dst_var}, m_state.vf[{fs}], {scales[sp]});")
            else:
                body.append(f"    aotAbs({dest}u, {dst_var}, m_state.vf[{fs}]);")
        elif uk == "CLIP":
            if l["kind"] != "FCSET":
                body.append(f"    m_workingClip = ((m_workingClip << 6) | aotClipFlags(m_state.vf[{u['fs']}], m_state.vf[{u['ft']}][3])) & 0xFFFFFFu;")
                body.append(f"    const uint32_t uclip_{idx} = m_workingClip;")

        # Emit lower op
        lk = l["kind"]
        if has_eff_l_vf:
            body.append(f"    float lvf_{idx}[4]{{}};")
        if lk == "ibit":
            imm_val = m["lo"]
            body.append(f"    {{ uint32_t rawI = 0x{imm_val:08X}u; float fI = 0.0f; std::memcpy(&fI, &rawI, 4u); m_state.i = vuNormalizeOperand(fI); }}")
        elif lk == "LQ":
            if has_eff_l_vf:
                body.append(f"    {{ uint32_t a = (static_cast<uint32_t>(m_state.vi[{l['vis']}] + ({l['imm11']})) * 16u) & (dataSize - 1u); if (a + 16u <= dataSize) std::memcpy(lvf_{idx}, vuData + a, 16u); }}")
        elif lk == "LQI":
            if has_eff_l_vf:
                body.append(f"    {{ uint32_t a = (static_cast<uint32_t>(m_state.vi[{l['vis']}]) * 16u) & (dataSize - 1u); if (a + 16u <= dataSize) std::memcpy(lvf_{idx}, vuData + a, 16u); }}")
            if l["vis"] != 0:
                body.append(f"    const int32_t oldVi_{idx} = m_state.vi[{l['vis']}];")
                body.append(f"    m_state.vi[{l['vis']}] = static_cast<int32_t>(static_cast<int16_t>((oldVi_{idx} + 1) & 0xFFFF));")
        elif lk == "LQD":
            if l["vis"] != 0:
                body.append(f"    const int32_t oldVi_{idx} = m_state.vi[{l['vis']}];")
                body.append(f"    m_state.vi[{l['vis']}] = static_cast<int32_t>(static_cast<int16_t>((oldVi_{idx} - 1) & 0xFFFF));")
            if has_eff_l_vf:
                body.append(f"    {{ uint32_t a = (static_cast<uint32_t>(m_state.vi[{l['vis']}]) * 16u) & (dataSize - 1u); if (a + 16u <= dataSize) std::memcpy(lvf_{idx}, vuData + a, 16u); }}")
        elif lk == "SQ":
            if t > xg_t:
                body.append(f"    if (m_xgkick.active) {{ for (uint32_t xg = 0; xg < {t - xg_t}u && m_xgkick.active; ++xg) self->progressXgkick(); }}")
                xg_t = t
            body.append(f"    {{ uint32_t a = (static_cast<uint32_t>(m_state.vi[{l['vit']}] + ({l['imm11']})) * 16u) & (dataSize - 1u);")
            for c in lanes_list(l["dest"]):
                body.append(f"      std::memcpy(vuData + a + {c * 4}u, &m_state.vf[{l['fs']}][{c}], 4u);")
            body.append("    }")
        elif lk == "SQI":
            if t > xg_t:
                body.append(f"    if (m_xgkick.active) {{ for (uint32_t xg = 0; xg < {t - xg_t}u && m_xgkick.active; ++xg) self->progressXgkick(); }}")
                xg_t = t
            body.append(f"    {{ uint32_t a = (static_cast<uint32_t>(m_state.vi[{l['vit']}]) * 16u) & (dataSize - 1u);")
            for c in lanes_list(l["dest"]):
                body.append(f"      std::memcpy(vuData + a + {c * 4}u, &m_state.vf[{l['fs']}][{c}], 4u);")
            body.append("    }")
            if l["vit"] != 0:
                body.append(f"    const int32_t oldVi_{idx} = m_state.vi[{l['vit']}];")
                body.append(f"    m_state.vi[{l['vit']}] = static_cast<int32_t>(static_cast<int16_t>((oldVi_{idx} + 1) & 0xFFFF));")
        elif lk == "SQD":
            if t > xg_t:
                body.append(f"    if (m_xgkick.active) {{ for (uint32_t xg = 0; xg < {t - xg_t}u && m_xgkick.active; ++xg) self->progressXgkick(); }}")
                xg_t = t
            if l["vit"] != 0:
                body.append(f"    const int32_t oldVi_{idx} = m_state.vi[{l['vit']}];")
                body.append(f"    m_state.vi[{l['vit']}] = static_cast<int32_t>(static_cast<int16_t>((oldVi_{idx} - 1) & 0xFFFF));")
            body.append(f"    {{ uint32_t a = (static_cast<uint32_t>(m_state.vi[{l['vit']}]) * 16u) & (dataSize - 1u);")
            for c in lanes_list(l["dest"]):
                body.append(f"      std::memcpy(vuData + a + {c * 4}u, &m_state.vf[{l['fs']}][{c}], 4u);")
            body.append("    }")
        elif lk == "ILW":
            if l["vit"] != 0:
                comp = 0 if (l["dest"] & 0x8) else (1 if (l["dest"] & 0x4) else (2 if (l["dest"] & 0x2) else 3))
                body.append(f"    int32_t lvi_{idx} = m_state.vi[{l['vit']}];")
                body.append(f"    {{ uint32_t a = (static_cast<uint32_t>(m_state.vi[{l['vis']}] + ({l['imm11']})) * 16u) & (dataSize - 1u); if (a + 16u <= dataSize) {{ uint32_t v = 0u; std::memcpy(&v, vuData + a + {comp * 4}u, 4u); lvi_{idx} = static_cast<int32_t>(static_cast<int16_t>(v & 0xFFFFu)); }} }}")
        elif lk == "ILWR":
            if l["vit"] != 0:
                comp = 0 if (l["dest"] & 0x8) else (1 if (l["dest"] & 0x4) else (2 if (l["dest"] & 0x2) else 3))
                body.append(f"    int32_t lvi_{idx} = m_state.vi[{l['vit']}];")
                body.append(f"    {{ uint32_t a = (static_cast<uint32_t>(static_cast<uint16_t>(m_state.vi[{l['vis']}])) * 16u) & (dataSize - 1u); if (a + 16u <= dataSize) {{ uint32_t v = 0u; std::memcpy(&v, vuData + a + {comp * 4}u, 4u); lvi_{idx} = static_cast<int32_t>(static_cast<int16_t>(v & 0xFFFFu)); }} }}")
        elif lk in ("ISW", "ISWR"):
            if t > xg_t:
                body.append(f"    if (m_xgkick.active) {{ for (uint32_t xg = 0; xg < {t - xg_t}u && m_xgkick.active; ++xg) self->progressXgkick(); }}")
                xg_t = t
            addr_expr = f"(static_cast<uint32_t>(m_state.vi[{l['vis']}] + ({l['imm11']})) * 16u)" if lk == "ISW" else f"(static_cast<uint32_t>(static_cast<uint16_t>(m_state.vi[{l['vis']}])) * 16u)"
            body.append(f"    {{ uint32_t a = {addr_expr} & (dataSize - 1u); if (a + 16u <= dataSize) {{ const uint32_t val = static_cast<uint32_t>(static_cast<uint16_t>(m_state.vi[{l['vit']}] & 0xFFFF));")
            for c in lanes_list(l["dest"]):
                body.append(f"      std::memcpy(vuData + a + {c * 4}u, &val, 4u);")
            body.append("    } }")
        elif lk == "FCSET":
            body.append(f"    m_workingClip = 0x{l['imm24']:X}u; const uint32_t lclip_{idx} = m_workingClip;")
        elif lk == "FCEQ":
            body.append(f"    m_state.vi[1] = ((m_state.clip & 0xFFFFFFu) == 0x{l['imm24']:X}u) ? 1 : 0;")
        elif lk == "FCAND":
            body.append(f"    m_state.vi[1] = ((m_state.clip & 0x{l['imm24']:X}u) != 0u) ? 1 : 0;")
        elif lk == "FCOR":
            body.append(f"    m_state.vi[1] = ((m_state.clip | 0x{l['imm24']:X}u) == 0xFFFFFFu) ? 1 : 0;")
        elif lk == "FCGET":
            if l["vit"] != 0:
                body.append(f"    m_state.vi[{l['vit']}] = static_cast<int32_t>(m_state.clip & 0x0FFFu);")
        elif lk == "DIV":
            body.append(f"    float lq_{idx} = 0.0f; uint32_t lqdi_{idx} = 0u; aotDiv(self, m_state.vf[{l['fs']}][{l['fsf']}], m_state.vf[{l['ft']}][{l['ftf']}], lq_{idx}, lqdi_{idx});")
        elif lk == "SQRT":
            body.append(f"    float lq_{idx} = 0.0f; uint32_t lqdi_{idx} = 0u; aotSqrt(self, m_state.vf[{l['ft']}][{l['ftf']}], lq_{idx}, lqdi_{idx});")
        elif lk == "RSQRT":
            body.append(f"    float lq_{idx} = 0.0f; uint32_t lqdi_{idx} = 0u; aotRsqrt(self, m_state.vf[{l['fs']}][{l['fsf']}], m_state.vf[{l['ft']}][{l['ftf']}], lq_{idx}, lqdi_{idx});")
        elif lk == "ERLENG":
            fs = l["fs"]
            pvar = f"lp_{idx}"
            body.append(f"    const float ex_{idx} = vuNormalizeOperand(m_state.vf[{fs}][0]); const float ey_{idx} = vuNormalizeOperand(m_state.vf[{fs}][1]); const float ez_{idx} = vuNormalizeOperand(m_state.vf[{fs}][2]);")
            body.append(f"    const float el_{idx} = std::sqrt(ex_{idx} * ex_{idx} + ey_{idx} * ey_{idx} + ez_{idx} * ez_{idx});")
            body.append(f"    float {pvar} = el_{idx} != 0.0f ? 1.0f / el_{idx} : el_{idx}; uint32_t ignoredPFlags_{idx} = 0u; {pvar} = self->normalizeResult({pvar}, ignoredPFlags_{idx});")
            pending_p.append((t + l["efu_latency"], pvar))
            efu_resource_ready = t + l["efu_latency"] - 1
            had_efu = True
        elif lk == "MFP":
            if has_eff_l_vf:
                body.append(f"    lvf_{idx}[0] = m_state.p; lvf_{idx}[1] = m_state.p; lvf_{idx}[2] = m_state.p; lvf_{idx}[3] = m_state.p;")
        elif lk == "RNEXT":
            body.append(f"    {{ const uint32_t x = (m_state.r >> 4) & 1u; const uint32_t y = (m_state.r >> 22) & 1u; m_state.r = (((m_state.r << 1) ^ x ^ y) & 0x007FFFFFu) | 0x3F800000u; }}")
            if has_eff_l_vf:
                body.append(f"    {{ float rv = 0.0f; std::memcpy(&rv, &m_state.r, 4u); lvf_{idx}[0]=rv; lvf_{idx}[1]=rv; lvf_{idx}[2]=rv; lvf_{idx}[3]=rv; }}")
        elif lk == "RGET":
            if has_eff_l_vf:
                body.append(f"    {{ float rv = 0.0f; std::memcpy(&rv, &m_state.r, 4u); lvf_{idx}[0]=rv; lvf_{idx}[1]=rv; lvf_{idx}[2]=rv; lvf_{idx}[3]=rv; }}")
        elif lk == "RINIT":
            body.append(f"    {{ uint32_t rb = 0u; std::memcpy(&rb, &m_state.vf[{l['fs']}][{l['comp']}], 4u); m_state.r = 0x3F800000u | (rb & 0x007FFFFFu); }}")
        elif lk == "RXOR":
            body.append(f"    {{ uint32_t rb = 0u; std::memcpy(&rb, &m_state.vf[{l['fs']}][{l['comp']}], 4u); m_state.r = 0x3F800000u | ((m_state.r ^ rb) & 0x007FFFFFu); }}")
        elif lk == "XGKICK":
            if t > xg_t:
                body.append(f"    if (m_xgkick.active) {{ for (uint32_t xg = 0; xg < {t - xg_t}u && m_xgkick.active; ++xg) self->progressXgkick(); }}")
                xg_t = t
            body.append(f"    self->startXgkick(static_cast<uint32_t>(static_cast<uint16_t>(m_state.vi[{l['vis']}])));")
        elif lk == "MOVE":
            if has_eff_l_vf:
                body.append(f"    std::memcpy(lvf_{idx}, m_state.vf[{l['fs']}], 16u);")
        elif lk == "MR32":
            if has_eff_l_vf:
                body.append(f"    lvf_{idx}[0] = m_state.vf[{l['fs']}][1]; lvf_{idx}[1] = m_state.vf[{l['fs']}][2]; lvf_{idx}[2] = m_state.vf[{l['fs']}][3]; lvf_{idx}[3] = m_state.vf[{l['fs']}][0];")
        elif lk == "MTIR":
            if l["vit"] != 0:
                body.append(f"    {{ uint32_t w = 0u; std::memcpy(&w, &m_state.vf[{l['fs']}][{l['fsf']}], 4u); m_state.vi[{l['vit']}] = static_cast<int32_t>(static_cast<int16_t>(w & 0xFFFFu)); }}")
        elif lk == "MFIR":
            if has_eff_l_vf:
                body.append(f"    {{ float f = 0.0f; int32_t s = static_cast<int32_t>(static_cast<int16_t>(m_state.vi[{l['vis']}])); std::memcpy(&f, &s, 4u); lvf_{idx}[0]=f; lvf_{idx}[1]=f; lvf_{idx}[2]=f; lvf_{idx}[3]=f; }}")
        elif lk in ("IADDIU", "ISUBIU"):
            if l["vit"] != 0:
                op_sign = "+" if lk == "IADDIU" else "-"
                body.append(f"    const int32_t oldVi_{idx} = m_state.vi[{l['vit']}];")
                body.append(f"    m_state.vi[{l['vit']}] = static_cast<int32_t>(static_cast<int16_t>((m_state.vi[{l['vis']}] {op_sign} ({l['imm15']})) & 0xFFFF));")
        elif lk == "IADDI":
            if l["vit"] != 0:
                body.append(f"    const int32_t oldVi_{idx} = m_state.vi[{l['vit']}];")
                body.append(f"    m_state.vi[{l['vit']}] = static_cast<int32_t>(static_cast<int16_t>((m_state.vi[{l['vis']}] + ({l['imm5']})) & 0xFFFF));")
        elif lk in ("IADD", "ISUB", "IAND", "IOR"):
            if l["vid"] != 0:
                body.append(f"    const int32_t oldVi_{idx} = m_state.vi[{l['vid']}];")
                if lk == "IADD": body.append(f"    m_state.vi[{l['vid']}] = static_cast<int32_t>(static_cast<int16_t>((m_state.vi[{l['vis']}] + m_state.vi[{l['vit']}]) & 0xFFFF));")
                elif lk == "ISUB": body.append(f"    m_state.vi[{l['vid']}] = static_cast<int32_t>(static_cast<int16_t>((m_state.vi[{l['vis']}] - m_state.vi[{l['vit']}]) & 0xFFFF));")
                elif lk == "IAND": body.append(f"    m_state.vi[{l['vid']}] = m_state.vi[{l['vis']}] & m_state.vi[{l['vit']}];")
                else: body.append(f"    m_state.vi[{l['vid']}] = m_state.vi[{l['vis']}] | m_state.vi[{l['vit']}];")
        elif lk in ("FSEQ", "FSAND", "FSOR"):
            if l["vit"] != 0:
                if lk == "FSEQ": body.append(f"    m_state.vi[{l['vit']}] = ((m_state.status & 0xFFFu) == 0x{l['imm12']:X}u) ? 1 : 0;")
                elif lk == "FSAND": body.append(f"    m_state.vi[{l['vit']}] = static_cast<int32_t>(m_state.status & 0x{l['imm12']:X}u);")
                else: body.append(f"    m_state.vi[{l['vit']}] = ((m_state.status & 0x{l['imm12']:X}u) != 0u) ? 1 : 0;")
        elif lk in ("FMEQ", "FMAND", "FMOR"):
            if l["vit"] != 0:
                if lk == "FMEQ": body.append(f"    m_state.vi[{l['vit']}] = ((m_state.mac & 0xFFFFu) == static_cast<uint16_t>(m_state.vi[{l['vis']}])) ? 1 : 0;")
                elif lk == "FMAND": body.append(f"    m_state.vi[{l['vit']}] = static_cast<int32_t>(m_state.mac & static_cast<uint16_t>(m_state.vi[{l['vis']}]));")
                else: body.append(f"    m_state.vi[{l['vit']}] = ((m_state.mac & static_cast<uint16_t>(m_state.vi[{l['vis']}])) != 0u) ? 1 : 0;")
        elif lk == "XTOP":
            if l["vit"] != 0: body.append(f"    m_state.vi[{l['vit']}] = static_cast<int32_t>(m_state.top & 0x3FFu);")
        elif lk == "XITOP":
            if l["vit"] != 0: body.append(f"    m_state.vi[{l['vit']}] = static_cast<int32_t>(m_state.itop & 0x3FFu);")
        elif lk == "B":
            body.append(f"    m_state.branchPending = true; m_state.branchTarget = 0x{l['target']:X}u; m_state.branchDelay = 1u;")
        elif lk == "BAL":
            body.append(f"    m_state.branchPending = true; m_state.branchTarget = 0x{l['target']:X}u; m_state.branchDelay = 1u;")
            if l["vit"] != 0: body.append(f"    m_state.vi[{l['vit']}] = {(m['pc'] + 16) // 8};")
        elif lk == "JR":
            body.append(f"    m_state.branchPending = true; m_state.branchTarget = (static_cast<uint32_t>(static_cast<uint16_t>(m_state.vi[{l['vis']}])) * 8u) & 0x{code_size - 1:X}u; m_state.branchDelay = 1u;")
        elif lk == "JALR":
            body.append(f"    m_state.branchPending = true; m_state.branchTarget = (static_cast<uint32_t>(static_cast<uint16_t>(m_state.vi[{l['vis']}])) * 8u) & 0x{code_size - 1:X}u; m_state.branchDelay = 1u;")
            if l["vit"] != 0: body.append(f"    m_state.vi[{l['vit']}] = {(m['pc'] + 16) // 8};")
        elif lk in ("IBEQ", "IBNE", "IBLTZ", "IBGTZ", "IBLEZ", "IBGEZ"):
            # Check if previous pair (without stall) set delaysNextBranchRead for vis/vit
            vis_expr = f"m_state.vi[{l['vis']}]"
            vit_expr = f"m_state.vi[{l['vit']}]"
            if idx > 0 and t == prev_t + 1:
                pm, pu, pl = decoded_pairs[idx - 1]
                if pl["delays_branch"] and pl["write_vi"] != 0:
                    if pl["write_vi"] == l["vis"]: vis_expr = f"oldVi_{idx - 1}"
                    if pl["write_vi"] == l["vit"]: vit_expr = f"oldVi_{idx - 1}"
            conds = {
                "IBEQ": f"static_cast<int16_t>({vis_expr}) == static_cast<int16_t>({vit_expr})",
                "IBNE": f"static_cast<int16_t>({vis_expr}) != static_cast<int16_t>({vit_expr})",
                "IBLTZ": f"static_cast<int16_t>({vis_expr}) < 0",
                "IBGTZ": f"static_cast<int16_t>({vis_expr}) > 0",
                "IBLEZ": f"static_cast<int16_t>({vis_expr}) <= 0",
                "IBGEZ": f"static_cast<int16_t>({vis_expr}) >= 0",
            }
            body.append(f"    if ({conds[lk]}) {{ m_state.branchPending = true; m_state.branchTarget = 0x{l['target']:X}u; m_state.branchDelay = 1u; }}")

        # Update ACC immediately (1-cycle forward latency)
        if u["write_acc"] != 0:
            for c in lanes_list(u["write_acc"]):
                body.append(f"    m_state.acc[{c}] = uacc_{idx}[{c}];")

        # Schedule VF/Flag writes at t + 4
        if has_u_vf:
            pending_vf.append((t + 4, f"uvf_{idx}", u_reg, u_lanes))
            for c in lanes_list(u_lanes):
                vf_ready[u_reg][c] = t + 4
        if has_eff_l_vf:
            pending_vf.append((t + 4, f"lvf_{idx}", l_reg, eff_l_lanes))
            for c in lanes_list(eff_l_lanes):
                vf_ready[l_reg][c] = t + 4
        if emit_u_flags:
            pending_flags.append((t + 4, f"uf_{idx}"))
            flag_ready = t + 4
        if lk == "FCSET":
            pending_clip.append((t + 4, f"lclip_{idx}"))
            flag_ready = t + 4
        elif uk == "CLIP":
            pending_clip.append((t + 4, f"uclip_{idx}"))
            flag_ready = t + 4
        if l.get("vi_latency", 0) > 0 and l["write_vi"] != 0:
            pending_vi.append((t + 4, f"lvi_{idx}", l["write_vi"]))
            vi_ready[l["write_vi"]] = t + 4
        if l.get("uses_fdiv"):
            lat = l["fdiv_lat"]
            pending_q = (t + lat, f"lq_{idx}", f"lqdi_{idx}")
            q_ready = t + lat

        prev_t = t
        t += 1

        # Advance PC & handle branch / ebit at end of pair
        next_pc = (m["pc"] + 8) & (code_size - 1)
        body.append(f"    m_state.pc = 0x{next_pc:X}u;")
        body.append("    if (m_state.branchPending) { if (m_state.branchDelay == 0u) { m_state.pc = m_state.branchTarget & 0x3FFFu; m_state.branchPending = false; } else { --m_state.branchDelay; } }")
        if idx > 0 and decoded_pairs[idx - 1][0]["e_bit"]:
            body.append("    programEnded = true;")
        elif m["e_bit"]:
            body.append("    m_state.ebit = true;")

    # End of block: flush remaining cycle count, advance XGKICK, and queue remaining pending VF/Flags
    lines_out: List[str] = []
    fn_name = f"aotBlock_{b_start:04X}"
    lines_out.append(f"    // Static block 0x{b_start:04X}..0x{blk[-1]['pc']:04X} ({len(blk)} pairs, {t} cycles)")
    lines_out.append(f"    static void {fn_name}(const MenuAotCtx &ctx) {{")
    lines_out.append("    VU1Interpreter *self = ctx.self;")
    lines_out.append("    auto &m_state = self->m_state;")
    lines_out.append("    auto &m_cycle = self->m_cycle;")
    lines_out.append("    auto &m_xgkick = self->m_xgkick;")
    lines_out.append("    auto &m_workingClip = self->m_workingClip;")
    lines_out.append("    auto &m_vfReady = self->m_vfReady;")
    lines_out.append("    auto &m_viReady = self->m_viReady;")
    lines_out.append("    auto &m_efuResourceReady = self->m_efuResourceReady;")
    lines_out.append("    uint8_t *vuData = ctx.vuData;")
    lines_out.append("    uint32_t dataSize = ctx.dataSize;")
    lines_out.append("    bool &programEnded = ctx.programEnded;")
    lines_out.extend(body)
    lines_out.append(f"    m_cycle += {t}ull;")
    lines_out.append("    m_state.cycles = m_cycle;")
    if t > xg_t:
        lines_out.append(f"    if (m_xgkick.active) {{ for (uint32_t xg = 0; xg < {t - xg_t}u && m_xgkick.active; ++xg) self->progressXgkick(); }}")
    for rt, var, reg, lanes in pending_vf:
        rem = rt - t
        if rem <= 0:
            for c in lanes_list(lanes):
                lines_out.append(f"    m_state.vf[{reg}][{c}] = {var}[{c}];")
        else:
            lines_out.append(f"    self->queueVfWrite({reg}u, {lanes}u, {var}, {rem}u);")
            for c in lanes_list(lanes):
                lines_out.append(f"    m_vfReady[{reg}][{c}] = std::max(m_vfReady[{reg}][{c}], m_cycle + {rem}ull);")
    for rt, var, reg in pending_vi:
        rem = rt - t
        if rem <= 0:
            lines_out.append(f"    m_state.vi[{reg}] = {var};")
        else:
            lines_out.append(f"    self->queueViWrite({reg}u, {var}, {rem}u);")
            lines_out.append(f"    m_viReady[{reg}] = std::max(m_viReady[{reg}], m_cycle + {rem}ull);")
    for rt, fp in pending_flags:
        rem = rt - t
        if rem <= 0:
            lines_out.append(f"    commitStaticFlags(m_state, {fp}_mac, {fp}_st, {fp}_ex);")
        else:
            lines_out.append(f"    queueStaticFlags(self, {fp}_mac, {fp}_st, {fp}_ex, {rem}u);")
    for rt, cv in pending_clip:
        rem = rt - t
        if rem <= 0:
            lines_out.append(f"    m_state.clip = {cv};")
        else:
            lines_out.append(f"    queueStaticClip(self, {cv}, {rem}u);")
    if pending_q is not None:
        rt, qv, qdi = pending_q
        rem = rt - t
        if rem <= 0:
            lines_out.append(f"    m_state.q = {qv}; m_state.status = (m_state.status & 0xFCFu) | {qdi} | ({qdi} << 6);")
        else:
            lines_out.append(f"    self->queueQ({qv}, {rem}u, {qdi});")
    # Do not specialize blocks that leave an EFU result pending: the generated
    # function boundary does not yet preserve every private P-pipeline detail.
    if any(rt > t for rt, _ in pending_p):
        return None
    for rt, pvar in pending_p:
        rem = rt - t
        lines_out.append(f"    m_state.p = {pvar}; m_efuResourceReady = m_cycle;")
    if had_efu and not pending_p:
        lines_out.append("    m_efuResourceReady = m_cycle;")
    # If the last pair set delaysNextBranchRead and next block might start with branch, recordViWriteForBranch!
    last_m, last_u, last_l = decoded_pairs[-1]
    if last_l["delays_branch"] and last_l["write_vi"] != 0:
        wvi = last_l["write_vi"]
        lines_out.append(f"    self->recordViWriteForBranch({wvi}u, oldVi_{len(decoded_pairs) - 1});")
    lines_out.append("    m_state.vf[0][0] = 0.0f; m_state.vf[0][1] = 0.0f; m_state.vf[0][2] = 0.0f; m_state.vf[0][3] = 1.0f;")
    lines_out.append("    m_state.vi[0] = 0;")
    lines_out.append("    }")
    has_xg = any(l["kind"] == "XGKICK" for _, _, l in decoded_pairs)
    writes_flags = any(u["writes_flags"] or u["kind"] == "CLIP" or l["kind"] in ("FCSET", "FSSET", "DIV", "SQRT", "RSQRT") for _, u, l in decoded_pairs)
    early_vf_mask = 0
    any_vf_mask = 0
    for idx_p, (_, u_p, l_p) in enumerate(decoded_pairs):
        m_p = 0
        for reg_c in (u_p.get("reads_vf") or []):
            r_idx = reg_c[0] if isinstance(reg_c, tuple) else reg_c
            if r_idx: m_p |= (1 << r_idx)
        for reg_c in (l_p.get("reads_vf") or []):
            r_idx = reg_c[0] if isinstance(reg_c, tuple) else reg_c
            if r_idx: m_p |= (1 << r_idx)
        uw = u_p.get("write_vf", (0, 0))[0]
        lw = l_p.get("write_vf", (0, 0))[0]
        if uw: m_p |= (1 << uw)
        if lw: m_p |= (1 << lw)
        any_vf_mask |= m_p
        if idx_p < 4:
            early_vf_mask |= m_p
    return (fn_name, lines_out, t, has_xg, any_reads_flags, writes_flags, early_vf_mask, any_vf_mask)


def generate_cpp(code: bytes, active_end: int, out_path: str, split_recovery: bool = True) -> None:
    pairs, block_starts = analyze_cfg(code, active_end)
    if split_recovery:
        block_starts = add_recovery_splits(code, pairs, block_starts, active_end)
    code_hash = hashlib.sha256(code).hexdigest()
    words = [struct.unpack_from("<I", code, i)[0] for i in range(0, active_end, 4)]

    lines: List[str] = []
    lines.append("// Auto-generated by tools/vu1_compiler/compile_vu1.py (P2.2b) — DO NOT EDIT")
    lines.append(f"// Source SHA-256: {code_hash}")
    lines.append("    static constexpr uint32_t kMenuAotActiveBytes = 0x%Xu;" % active_end)
    lines.append("    static constexpr uint32_t kMenuAotAnchor0 = 0x%08Xu;" % words[0])
    lines.append("    static constexpr uint32_t kMenuAotAnchor1 = 0x%08Xu;" % words[1])
    lines.append("    static constexpr uint32_t kMenuAotAnchorMid = 0x%08Xu;" % words[len(words) // 2])
    lines.append("    static constexpr uint32_t kMenuAotAnchorEnd = 0x%08Xu;" % words[-1])
    lines.append("")
    lines.append("    static thread_local const VU1Interpreter *s_cachedInterp = nullptr;")
    lines.append("    static thread_local const uint8_t *s_cachedCode = nullptr;")
    lines.append("    static thread_local uint64_t s_cachedGen = UINT64_MAX;")
    lines.append("    static thread_local bool s_cachedMatch = false;")
    lines.append("    bool aotMatched = false;")
    lines.append("    if (aotMenuEnabled && !capture && !profilePairs && m_unit == Unit::VU1 && codeSize == 16384u && trackedVuCode)")
    lines.append("    {")
    lines.append("        uint32_t w0 = 0, w1 = 0, wm = 0, we = 0;")
    lines.append("        std::memcpy(&w0, vuCode + 0u, 4u);")
    lines.append("        std::memcpy(&w1, vuCode + 4u, 4u);")
    lines.append(f"        std::memcpy(&wm, vuCode + {(len(words) // 2) * 4}u, 4u);")
    lines.append(f"        std::memcpy(&we, vuCode + {active_end - 4}u, 4u);")
    lines.append("        if (w0 == kMenuAotAnchor0 && w1 == kMenuAotAnchor1 && wm == kMenuAotAnchorMid && we == kMenuAotAnchorEnd)")
    lines.append("        {")
    lines.append("            if (m_decodedCodeCacheValid && s_cachedInterp == this && s_cachedCode == vuCode && s_cachedGen == codeGeneration)")
    lines.append("            {")
    lines.append("                aotMatched = s_cachedMatch;")
    lines.append("            }")
    lines.append("            else")
    lines.append("            {")
    lines.append("                uint64_t h = 14695981039346656037ull;")
    lines.append("                for (uint32_t i = 0; i < kMenuAotActiveBytes; i += 8u)")
    lines.append("                {")
    lines.append("                    uint64_t v = 0; std::memcpy(&v, vuCode + i, 8u); h ^= v; h *= 1099511628211ull;")
    lines.append("                }")
    fnv = 14695981039346656037
    for i in range(0, active_end, 8):
        val, = struct.unpack_from("<Q", code, i)
        fnv ^= val
        fnv = (fnv * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    lines.append(f"                aotMatched = (h == {fnv}ull);")
    lines.append("                if (m_decodedCodeCacheValid) { s_cachedInterp = this; s_cachedCode = vuCode; s_cachedGen = codeGeneration; s_cachedMatch = aotMatched; }")
    lines.append("            }")
    lines.append("        }")
    lines.append("    }")
    # Helpers for raw FMAC + static flags inside MenuAotKernel (separate static functions, not inlined into VU1Interpreter::run)
    lines.append("    struct MenuAotCtx { VU1Interpreter *self; uint8_t *vuData; uint32_t dataSize; bool &programEnded; };")
    lines.append("    struct MenuAotKernel {")
    lines.append("    static inline void aotFmacVecFast(VU1Interpreter *self, uint8_t dest, bool hasAcc, int8_t signB, bool isMul, float *dst, const float *a, const float *b) {")
    lines.append("        const float *acc = self->m_state.acc;")
    lines.append("        for (uint32_t c = 0; c < 4u; ++c) {")
    lines.append("            if ((dest & (1u << (3u - c))) == 0u) continue;")
    lines.append("            if (hasAcc) { const float p = a[c] * b[c]; dst[c] = (signB >= 0) ? (acc[c] + p) : (acc[c] - p); }")
    lines.append("            else if (isMul) { dst[c] = a[c] * b[c]; }")
    lines.append("            else { dst[c] = (signB >= 0) ? (a[c] + b[c]) : (a[c] - b[c]); }")
    lines.append("        }")
    lines.append("    }")
    lines.append("    static inline void aotFmacBcFast(VU1Interpreter *self, uint8_t dest, bool hasAcc, int8_t signB, bool isMul, float *dst, const float *a, float bn) {")
    lines.append("        const float *acc = self->m_state.acc;")
    lines.append("        for (uint32_t c = 0; c < 4u; ++c) {")
    lines.append("            if ((dest & (1u << (3u - c))) == 0u) continue;")
    lines.append("            if (hasAcc) { const float p = a[c] * bn; dst[c] = (signB >= 0) ? (acc[c] + p) : (acc[c] - p); }")
    lines.append("            else if (isMul) { dst[c] = a[c] * bn; }")
    lines.append("            else { dst[c] = (signB >= 0) ? (a[c] + bn) : (a[c] - bn); }")
    lines.append("        }")
    lines.append("    }")
    lines.append("    static inline void aotFmacVecRaw(VU1Interpreter *self, uint8_t dest, bool hasAcc, int8_t signB, bool isMul, float *dst, const float *a, const float *b, uint32_t &outMac, uint32_t &outStatus, uint32_t &outExtraSticky) {")
    lines.append("        const float *acc = self->m_state.acc;")
    lines.append("        uint8_t laneFlags[4]{}; uint32_t extraSticky = 0u;")
    lines.append("        for (uint32_t c = 0; c < 4u; ++c) {")
    lines.append("            if ((dest & vuLaneForComponent(c)) == 0u) continue;")
    lines.append("            const float an = vuNormalizeOperand(a[c]); const float bn = vuNormalizeOperand(b[c]);")
    lines.append("            long double exact = 0.0L;")
    lines.append("            if (hasAcc) {")
    lines.append("                const long double exactProd = static_cast<long double>(an) * static_cast<long double>(bn);")
    lines.append("                float tmpProd = 0.0f; extraSticky |= self->normalizeFmacExactResult(tmpProd, exactProd) & 0xFu;")
    lines.append("                const float accn = vuNormalizeOperand(acc[c]);")
    lines.append("                exact = (signB >= 0) ? (static_cast<long double>(accn) + exactProd) : (static_cast<long double>(accn) - exactProd);")
    lines.append("            } else if (isMul) { exact = static_cast<long double>(an) * static_cast<long double>(bn); }")
    lines.append("            else { exact = (signB >= 0) ? (static_cast<long double>(an) + static_cast<long double>(bn)) : (static_cast<long double>(an) - static_cast<long double>(bn)); }")
    lines.append("            laneFlags[c] = self->normalizeFmacExactResult(dst[c], exact);")
    lines.append("        }")
    lines.append("        uint32_t mac = 0u, st = 0u;")
    lines.append("        auto accumLane = [&](uint32_t f, uint32_t shift) {")
    lines.append("            mac |= ((f & 0x1u) << shift) | ((f & 0x2u) << (shift + 3u)) | ((f & 0x4u) << (shift + 6u)) | ((f & 0x8u) << (shift + 9u));")
    lines.append("            st |= f;")
    lines.append("        };")
    lines.append("        if (dest & 0x8u) accumLane(laneFlags[0], 3u);")
    lines.append("        if (dest & 0x4u) accumLane(laneFlags[1], 2u);")
    lines.append("        if (dest & 0x2u) accumLane(laneFlags[2], 1u);")
    lines.append("        if (dest & 0x1u) accumLane(laneFlags[3], 0u);")
    lines.append("        outMac = mac; outStatus = st; outExtraSticky = extraSticky;")
    lines.append("    }")
    lines.append("    static inline void aotFmacBcRaw(VU1Interpreter *self, uint8_t dest, bool hasAcc, int8_t signB, bool isMul, float *dst, const float *a, float bcRaw, uint32_t &outMac, uint32_t &outStatus, uint32_t &outExtraSticky) {")
    lines.append("        const float *acc = self->m_state.acc;")
    lines.append("        uint8_t laneFlags[4]{}; uint32_t extraSticky = 0u; const float bn = vuNormalizeOperand(bcRaw);")
    lines.append("        for (uint32_t c = 0; c < 4u; ++c) {")
    lines.append("            if ((dest & vuLaneForComponent(c)) == 0u) continue;")
    lines.append("            const float an = vuNormalizeOperand(a[c]); long double exact = 0.0L;")
    lines.append("            if (hasAcc) {")
    lines.append("                const long double exactProd = static_cast<long double>(an) * static_cast<long double>(bn);")
    lines.append("                float tmpProd = 0.0f; extraSticky |= self->normalizeFmacExactResult(tmpProd, exactProd) & 0xFu;")
    lines.append("                const float accn = vuNormalizeOperand(acc[c]);")
    lines.append("                exact = (signB >= 0) ? (static_cast<long double>(accn) + exactProd) : (static_cast<long double>(accn) - exactProd);")
    lines.append("            } else if (isMul) { exact = static_cast<long double>(an) * static_cast<long double>(bn); }")
    lines.append("            else { exact = (signB >= 0) ? (static_cast<long double>(an) + static_cast<long double>(bn)) : (static_cast<long double>(an) - static_cast<long double>(bn)); }")
    lines.append("            laneFlags[c] = self->normalizeFmacExactResult(dst[c], exact);")
    lines.append("        }")
    lines.append("        uint32_t mac = 0u, st = 0u;")
    lines.append("        auto accumLane = [&](uint32_t f, uint32_t shift) {")
    lines.append("            mac |= ((f & 0x1u) << shift) | ((f & 0x2u) << (shift + 3u)) | ((f & 0x4u) << (shift + 6u)) | ((f & 0x8u) << (shift + 9u));")
    lines.append("            st |= f;")
    lines.append("        };")
    lines.append("        if (dest & 0x8u) accumLane(laneFlags[0], 3u);")
    lines.append("        if (dest & 0x4u) accumLane(laneFlags[1], 2u);")
    lines.append("        if (dest & 0x2u) accumLane(laneFlags[2], 1u);")
    lines.append("        if (dest & 0x1u) accumLane(laneFlags[3], 0u);")
    lines.append("        outMac = mac; outStatus = st; outExtraSticky = extraSticky;")
    lines.append("    }")
    lines.append("    static inline void commitStaticFlags(VU1State &stObj, uint32_t mac, uint32_t st, uint32_t ex) {")
    lines.append("        stObj.mac = mac;")
    lines.append("        const uint32_t sticky = ((st | ex) & 0xFu) << 6;")
    lines.append("        stObj.status = (stObj.status & 0xFF0u) | sticky | (st & 0xFu);")
    lines.append("    }")
    lines.append("    static inline void queueStaticFlags(VU1Interpreter *self, uint32_t mac, uint32_t st, uint32_t ex, uint32_t latency) {")
    lines.append("        for (FlagPipelineEntry &entry : self->m_flagPipeline) {")
    lines.append("            if (!entry.valid) {")
    lines.append("                entry = {}; entry.valid = true; entry.issueCycle = self->m_cycle - (4u - latency); entry.readyCycle = self->m_cycle + latency;")
    lines.append("                entry.mac = mac; entry.status = st; entry.extraSticky = ex; entry.writesMac = true; entry.writesStatus = true;")
    lines.append("                ++self->m_activeFlagCount; self->m_maxPendingReadyCycle = std::max(self->m_maxPendingReadyCycle, entry.readyCycle); return;")
    lines.append("            }")
    lines.append("        }")
    lines.append("    }")
    lines.append("    static inline void aotMaxVec(uint8_t dest, float *dst, const float *a, const float *b) { for (uint32_t c = 0; c < 4u; ++c) if (dest & vuLaneForComponent(c)) { const float an = vuNormalizeOperand(a[c]); const float bn = vuNormalizeOperand(b[c]); dst[c] = (an > bn) ? an : bn; } }")
    lines.append("    static inline void aotMaxBc(uint8_t dest, float *dst, const float *a, float bcRaw) { const float bn = vuNormalizeOperand(bcRaw); for (uint32_t c = 0; c < 4u; ++c) if (dest & vuLaneForComponent(c)) { const float an = vuNormalizeOperand(a[c]); dst[c] = (an > bn) ? an : bn; } }")
    lines.append("    static inline void aotMiniVec(uint8_t dest, float *dst, const float *a, const float *b) { for (uint32_t c = 0; c < 4u; ++c) if (dest & vuLaneForComponent(c)) { const float an = vuNormalizeOperand(a[c]); const float bn = vuNormalizeOperand(b[c]); dst[c] = (an < bn) ? an : bn; } }")
    lines.append("    static inline void aotMiniBc(uint8_t dest, float *dst, const float *a, float bcRaw) { const float bn = vuNormalizeOperand(bcRaw); for (uint32_t c = 0; c < 4u; ++c) if (dest & vuLaneForComponent(c)) { const float an = vuNormalizeOperand(a[c]); dst[c] = (an < bn) ? an : bn; } }")
    lines.append("    static inline void aotItof(uint8_t dest, float *dst, const float *a, float scale) { for (uint32_t c = 0; c < 4u; ++c) if (dest & vuLaneForComponent(c)) { int32_t iv; std::memcpy(&iv, &a[c], 4u); dst[c] = static_cast<float>(iv) / scale; } }")
    lines.append("    static inline void aotFtoi(uint8_t dest, float *dst, const float *a, float scale) { for (uint32_t c = 0; c < 4u; ++c) if (dest & vuLaneForComponent(c)) { const double sc = static_cast<double>(vuNormalizeOperand(a[c])) * static_cast<double>(scale); int32_t iv = (sc >= 2147483647.0) ? 2147483647 : (sc <= -2147483648.0 ? (-2147483647 - 1) : static_cast<int32_t>(sc)); std::memcpy(&dst[c], &iv, 4u); } }")
    lines.append("    static inline void aotAbs(uint8_t dest, float *dst, const float *a) { for (uint32_t c = 0; c < 4u; ++c) if (dest & vuLaneForComponent(c)) dst[c] = std::fabs(vuNormalizeOperand(a[c])); }")
    lines.append("    static inline void queueStaticClip(VU1Interpreter *self, uint32_t clipVal, uint32_t latency) {")
    lines.append("        for (FlagPipelineEntry &entry : self->m_flagPipeline) {")
    lines.append("            if (!entry.valid) {")
    lines.append("                entry = {}; entry.valid = true; entry.issueCycle = self->m_cycle - (4u - latency); entry.readyCycle = self->m_cycle + latency;")
    lines.append("                entry.clip = clipVal & 0xFFFFFFu; entry.writesClip = true;")
    lines.append("                ++self->m_activeFlagCount; self->m_maxPendingReadyCycle = std::max(self->m_maxPendingReadyCycle, entry.readyCycle); return;")
    lines.append("            }")
    lines.append("        }")
    lines.append("    }")
    lines.append("    static inline uint32_t aotClipFlags(const float *fsVec, float wVal) {")
    lines.append("        uint32_t wBits = 0u; std::memcpy(&wBits, &wVal, 4u);")
    lines.append("        const int32_t limit = (wBits & 0x7F800000u) != 0u ? static_cast<int32_t>(wBits & 0x7FFFFFFFu) : 0x007FFFFF;")
    lines.append("        auto ex = [limit](float value, uint32_t signMask) { uint32_t bits = 0u; std::memcpy(&bits, &value, 4u); bits ^= signMask; int32_t ob = 0; std::memcpy(&ob, &bits, 4u); return ob > limit; };")
    lines.append("        uint32_t flags = 0u;")
    lines.append("        if (ex(fsVec[0], 0x00000000u)) flags |= 0x01u; if (ex(fsVec[0], 0x80000000u)) flags |= 0x02u;")
    lines.append("        if (ex(fsVec[1], 0x00000000u)) flags |= 0x04u; if (ex(fsVec[1], 0x80000000u)) flags |= 0x08u;")
    lines.append("        if (ex(fsVec[2], 0x00000000u)) flags |= 0x10u; if (ex(fsVec[2], 0x80000000u)) flags |= 0x20u;")
    lines.append("        return flags;")
    lines.append("    }")
    lines.append("    static inline void aotDiv(VU1Interpreter *self, float numRaw, float denRaw, float &outVal, uint32_t &outDi) {")
    lines.append("        const float num = vuNormalizeOperand(numRaw); const float den = vuNormalizeOperand(denRaw);")
    lines.append("        uint32_t di = 0u; float res = 0.0f;")
    lines.append("        if (den == 0.0f) { di = (num == 0.0f) ? 0x10u : 0x20u; res = (std::signbit(num) != std::signbit(den)) ? -std::numeric_limits<float>::max() : std::numeric_limits<float>::max(); }")
    lines.append("        else { res = num / den; }")
    lines.append("        uint32_t ign = 0u; outVal = self->normalizeResult(res, ign); outDi = di;")
    lines.append("    }")
    lines.append("    static inline void aotSqrt(VU1Interpreter *self, float raw, float &outVal, uint32_t &outDi) {")
    lines.append("        const float val = vuNormalizeOperand(raw); uint32_t ign = 0u;")
    lines.append("        outVal = self->normalizeResult(std::sqrt(std::fabs(val)), ign); outDi = (val < 0.0f) ? 0x10u : 0u;")
    lines.append("    }")
    lines.append("    static inline void aotRsqrt(VU1Interpreter *self, float numRaw, float denRaw, float &outVal, uint32_t &outDi) {")
    lines.append("        const float num = vuNormalizeOperand(numRaw); const float rad = vuNormalizeOperand(denRaw);")
    lines.append("        const float den = std::sqrt(std::fabs(rad)); uint32_t di = (rad < 0.0f) ? 0x10u : 0u; float res = 0.0f;")
    lines.append("        if (den != 0.0f) { res = num / den; }")
    lines.append("        else { di = (num == 0.0f) ? 0x10u : 0x20u; res = std::signbit(num) ? -std::numeric_limits<float>::max() : std::numeric_limits<float>::max(); }")
    lines.append("        uint32_t ign = 0u; outVal = self->normalizeResult(res, ign); outDi = di;")
    lines.append("    }")
    lines.append("")

    sorted_starts = sorted(block_starts)
    static_blocks: Dict[int, Tuple[str, int, int, bool, bool, bool, int, int]] = {}
    for idx, b_start in enumerate(sorted_starts):
        end = sorted_starts[idx + 1] if idx + 1 < len(sorted_starts) else active_end
        blk = pairs[b_start // 8 : end // 8]
        res = emit_static_block_fn(b_start, blk, len(code))
        if res is not None:
            fn_name, fn_lines, max_cyc, has_xg, reads_flags, writes_flags, early_vf, any_vf = res
            lines.extend(fn_lines)
            static_blocks[b_start] = (fn_name, max_cyc, len(blk), has_xg, reads_flags, writes_flags, early_vf, any_vf)

    lines.append("    };")
    lines.append("    struct MenuAotEntry { void (*fn)(const MenuAotCtx &); uint16_t maxCyc; uint16_t nPairs; bool hasXg; bool readsFlags; bool writesFlags; uint32_t earlyVfMask; uint32_t anyVfMask; };")
    lines.append("    static const std::array<MenuAotEntry, 2048> kMenuAotTable = []() {")
    lines.append("        std::array<MenuAotEntry, 2048> t{};")
    for b_start, (fn_name, max_cyc, n_pairs, has_xg, reads_flags, writes_flags, early_vf, any_vf) in sorted(static_blocks.items()):
        lines.append(f"        t[0x{b_start:04X}u >> 3] = {{ &MenuAotKernel::{fn_name}, {max_cyc}u, {n_pairs}u, {'true' if has_xg else 'false'}, {'true' if reads_flags else 'false'}, {'true' if writes_flags else 'false'}, 0x{early_vf:08X}u, 0x{any_vf:08X}u }};")
    lines.append("        return t;")
    lines.append("    }();")
    lines.append("    auto tryRunStaticAotBlock = [&]() -> bool {")
    lines.append("        auto recordCompiledMiss = [&](uint32_t maxCyc) {")
    lines.append("            if (!vu1Prof) return;")
    lines.append("            ++s_vu1Prof.aotMissPcHits[(m_state.pc >> 3) & 2047u];")
    lines.append("            const bool sampleGuard = s_vu1Prof.missSamplingEnabled && ((s_vu1Prof.missDispatchSequence & 63u) == 0u);")
    lines.append("            auto &sample = s_vu1Prof.aotMissSamples[(m_state.pc >> 3) & 2047u];")
    lines.append("            auto recordReady = [&](uint64_t ready) { const uint64_t delta = ready > m_cycle ? ready - m_cycle : 0u; sample.pendingReadyMin = std::min(sample.pendingReadyMin, delta); sample.pendingReadyMax = std::max(sample.pendingReadyMax, delta); };")
    lines.append("            if (m_state.branchPending || m_state.ebit || m_state.haltAfterDelaySlot) { ++s_vu1Prof.aotMissBranch; if (sampleGuard) ++sample.guardBranchSamples; return; }")
    lines.append("            if (m_fdiv.valid || m_activeEfuCount != 0u) { ++s_vu1Prof.aotMissFdivEfu; if (sampleGuard) { ++sample.guardFdivSamples; if (m_fdiv.valid) { sample.pendingKindMask |= 32u; recordReady(m_fdiv.readyCycle); } if (m_activeEfuCount) sample.pendingKindMask |= 64u; } return; }")
    lines.append("            const bool otherPipe = (m_activeFlagCount | m_activeStoreCount | m_activeVfWriteCount | m_activeViWriteCount | m_activeAccWriteCount) != 0u;")
    lines.append("            if (m_xgkick.active && otherPipe) { ++s_vu1Prof.aotMissBothXgPipe; if (sampleGuard) { ++sample.guardBothSamples; sample.pendingKindMask |= 128u; } }")
    lines.append("            else if (m_xgkick.active) { ++s_vu1Prof.aotMissXgkickOnly; if (sampleGuard) { ++sample.guardXgSamples; sample.pendingKindMask |= 128u; } }")
    lines.append("            else if (otherPipe) { ++s_vu1Prof.aotMissPipeOnly; if (sampleGuard) ++sample.guardPipeSamples; }")
    lines.append("            else if (m_cycle + maxCyc > budgetEnd) { ++s_vu1Prof.aotMissBudget; if (sampleGuard) ++sample.guardBudgetSamples; }")
    lines.append("            else return;")
    lines.append("            if (sampleGuard && otherPipe) {")
    lines.append("                for (const PendingVfWrite &w : m_vfWritePipeline) if (w.valid) { sample.pendingVfLaneMask[w.reg] |= w.laneMask; sample.pendingKindMask |= 1u; recordReady(w.readyCycle); }")
    lines.append("                for (const PendingViWrite &w : m_viWritePipeline) if (w.valid) { sample.pendingViMask |= (1u << w.reg); sample.pendingKindMask |= 2u; recordReady(w.readyCycle); }")
    lines.append("                for (const FlagPipelineEntry &w : m_flagPipeline) if (w.valid) { sample.pendingKindMask |= 4u; recordReady(w.readyCycle); }")
    lines.append("                for (const PendingStore &w : m_storePipeline) if (w.valid) { sample.pendingKindMask |= 8u; recordReady(w.readyCycle); }")
    lines.append("                for (const PendingAccWrite &w : m_accWritePipeline) if (w.valid) { sample.pendingKindMask |= 16u; recordReady(w.readyCycle); }")
    lines.append("            }")
    lines.append("        };")
    lines.append("        auto isOtherClean = [&]() -> bool {")
    lines.append("            return ((m_activeStoreCount | m_activeViWriteCount | m_activeAccWriteCount) == 0u) && !m_fdiv.valid && m_activeEfuCount == 0u && !m_state.branchPending && !m_state.ebit && !m_state.haltAfterDelaySlot;")
    lines.append("        };")
    lines.append("        auto canAcceptPendingVf = [&](const MenuAotEntry &e) -> bool {")
    lines.append("            if (m_activeVfWriteCount == 0u) return true;")
    lines.append("            const uint64_t endCyc = m_cycle + e.maxCyc;")
    lines.append("            for (const PendingVfWrite &w : m_vfWritePipeline) {")
    lines.append("                if (!w.valid) continue;")
    lines.append("                const uint32_t rbit = (w.reg < 32u) ? (1u << w.reg) : 0u;")
    lines.append("                if (w.readyCycle <= endCyc) {")
    lines.append("                    if (w.readyCycle > m_cycle + 4ull || (e.earlyVfMask & rbit) != 0u) return false;")
    lines.append("                } else {")
    lines.append("                    if ((e.anyVfMask & rbit) != 0u) return false;")
    lines.append("                }")
    lines.append("            }")
    lines.append("            return true;")
    lines.append("        };")
    lines.append("        auto commitVfUpTo = [&](uint64_t endCyc) {")
    lines.append("            for (PendingVfWrite &w : m_vfWritePipeline) {")
    lines.append("                if (!w.valid || w.readyCycle > endCyc) continue;")
    lines.append("                for (uint32_t c = 0u; c < 4u; ++c) {")
    lines.append("                    if ((w.laneMask & laneForComponent(c)) != 0u && m_vfLatestWrite[w.reg][c] == w.sequence)")
    lines.append("                        m_state.vf[w.reg][c] = w.value[c];")
    lines.append("                }")
    lines.append("                w = {};")
    lines.append("                --m_activeVfWriteCount;")
    lines.append("            }")
    lines.append("        };")
    lines.append("        auto commitFlagsUpTo = [&](uint64_t endCyc) {")
    lines.append("            while (m_activeFlagCount != 0u) {")
    lines.append("                FlagPipelineEntry *best = nullptr;")
    lines.append("                for (FlagPipelineEntry &fe : m_flagPipeline) {")
    lines.append("                    if (fe.valid && fe.readyCycle <= endCyc && (!best || fe.readyCycle < best->readyCycle || (fe.readyCycle == best->readyCycle && fe.issueCycle < best->issueCycle)))")
    lines.append("                        best = &fe;")
    lines.append("                }")
    lines.append("                if (!best) break;")
    lines.append("                if (best->writesMac) m_state.mac = best->mac;")
    lines.append("                if (best->writesStatus) {")
    lines.append("                    const uint32_t current = best->status & 0xFu;")
    lines.append("                    m_state.status = (m_state.status & 0xFF0u) | current | ((current | best->extraSticky) << 6);")
    lines.append("                }")
    lines.append("                if (best->writesSticky) {")
    lines.append("                    m_state.status = (m_state.status & 0x03Fu) | (best->status & 0xFC0u);")
    lines.append("                }")
    lines.append("                if (best->writesClip) m_state.clip = best->clip;")
    lines.append("                best->valid = false;")
    lines.append("                --m_activeFlagCount;")
    lines.append("            }")
    lines.append("        };")
    lines.append("        const bool aotHotEnabled = hotBlocksEnabled && m_hotBlockEnabled && s_vu1Prof.hotBlocksEnv && !capture && !profilePairs;")
    lines.append("        const MenuAotCtx ctx{this, vuData, dataSize, programEnded};")
    lines.append("        uint32_t chainHits = 0u;")
    lines.append("        for (;;) {")
    lines.append("            const MenuAotEntry &e = kMenuAotTable[(m_state.pc >> 3) & 2047u];")
    lines.append("            if (!e.fn) {")
    lines.append("                if (chainHits == 0u && vu1Prof) [[unlikely]] ++s_vu1Prof.aotMissNotCompiled;")
    lines.append("                break;")
    lines.append("            }")
    lines.append("            if (chainHits > 0u && aotHotEnabled && (m_state.pc == 0x22D0u || m_state.pc == 0x1F50u || m_state.pc == 0x1C58u || m_state.pc == 0x1778u || m_state.pc == 0x0F90u || m_state.pc == 0x1348u || m_state.pc == 0x14A0u)) break;")
    lines.append("            const bool flagOk = (m_activeFlagCount == 0u) || (!e.readsFlags && !e.writesFlags);")
    lines.append("            if (!isOtherClean() || !flagOk || (e.hasXg && m_xgkick.active) || m_cycle + e.maxCyc > budgetEnd || !canAcceptPendingVf(e)) {")
    lines.append("                if (chainHits == 0u) recordCompiledMiss(e.maxCyc);")
    lines.append("                break;")
    lines.append("            }")
    lines.append("            const uint64_t blockEndCyc = m_cycle + e.maxCyc;")
    lines.append("            if (m_activeFlagCount != 0u) commitFlagsUpTo(blockEndCyc);")
    lines.append("            if (m_activeVfWriteCount != 0u) commitVfUpTo(blockEndCyc);")
    lines.append("            e.fn(ctx);")
    lines.append("            ++chainHits;")
    lines.append("            if (vu1Prof) [[unlikely]] { ++s_vu1Prof.aotHits; s_vu1Prof.aotPairs += e.nPairs; }")
    lines.append("            if (programEnded || m_stopRequested || m_cycle >= budgetEnd) break;")
    lines.append("        }")
    lines.append("        g_vu1AotBlockHits += chainHits;")
    lines.append("        return chainHits != 0u;")
    lines.append("    };")

    os.makedirs(os.path.dirname(out_path), exist_ok=True)
    with open(out_path, "wb") as f:
        f.write(("\n".join(lines)).encode("utf-8"))
    print(f"Generated {out_path} ({len(lines)} lines, {len(static_blocks)}/{len(sorted_starts)} static blocks)")
    target_block = static_blocks.get(0x0220)
    if target_block is not None:
        _, target_cycles, target_pairs, _, _, _, _, _ = target_block
        print(f"Static target 0x0220: {target_pairs} pairs, {target_cycles} cycles, end=0x03D0 expected")


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--input", required=True)
    parser.add_argument("--output", required=True)
    parser.add_argument("--active-end", type=lambda x: int(x, 0), default=0x39F8)
    parser.add_argument("--no-recovery-splits", action="store_true", help="Generate the pre-split baseline for controlled comparisons")
    args = parser.parse_args()
    with open(args.input, "rb") as f:
        code = f.read()
    generate_cpp(code, args.active_end, args.output, split_recovery=not args.no_recovery_splits)


if __name__ == "__main__":
    main()
