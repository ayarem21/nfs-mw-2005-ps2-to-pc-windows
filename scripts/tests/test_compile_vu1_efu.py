import importlib.util
import unittest
from pathlib import Path


SCRIPT = Path(__file__).resolve().parents[1] / "compile_vu1.py"
SPEC = importlib.util.spec_from_file_location("compile_vu1", SCRIPT)
compile_vu1 = importlib.util.module_from_spec(SPEC)
assert SPEC and SPEC.loader
SPEC.loader.exec_module(compile_vu1)


NOP_UPPER = 0x000002FF
NOP_LOWER = 0x00000000
ERLENG = 0x81C0273F
MFP = 0x8024067C
CODE_SIZE = 0x4000


def pair(pc: int, lower: int) -> dict:
    return compile_vu1.decode_pair_meta(lower, NOP_UPPER, pc, CODE_SIZE)


class EfuStaticBlockTests(unittest.TestCase):
    def test_erleng_and_mfp_decode_architectural_fields(self):
        erl = compile_vu1.decode_lower_full(ERLENG, 0x02E0, CODE_SIZE)
        mfp = compile_vu1.decode_lower_full(MFP, 0x03B0, CODE_SIZE)
        self.assertIsNotNone(erl)
        self.assertEqual(erl["kind"], "ERLENG")
        self.assertEqual(erl["efu_latency"], 24)
        self.assertEqual(erl["reads_vf"], [(4, 0xE)])
        self.assertEqual(mfp["kind"], "MFP")
        self.assertEqual((mfp["ft"], mfp["dest"]), (4, 1))

    def test_pending_p_at_static_block_exit_is_conservatively_rejected(self):
        emitted = compile_vu1.emit_static_block_fn(0x02E0, [pair(0x02E0, ERLENG)], CODE_SIZE)
        self.assertIsNone(emitted)

    def test_mfp_before_and_at_ready_boundary_reads_correct_p(self):
        early = [pair(0x0200 + i * 8, NOP_LOWER) for i in range(26)]
        early[0] = pair(0x0200, ERLENG)
        early[1] = pair(0x0208, MFP)
        late = [pair(0x0200 + i * 8, NOP_LOWER) for i in range(26)]
        late[0] = pair(0x0200, ERLENG)
        late[24] = pair(0x0200 + 24 * 8, MFP)
        early_result = compile_vu1.emit_static_block_fn(0x0200, early, CODE_SIZE)
        late_result = compile_vu1.emit_static_block_fn(0x0200, late, CODE_SIZE)
        self.assertIsNotNone(early_result)
        self.assertIsNotNone(late_result)
        early_text = "\n".join(early_result[1])
        late_lines = late_result[1]
        commit_index = next(i for i, line in enumerate(late_lines) if "m_state.p = lp_0" in line)
        mfp_index = next(i for i, line in enumerate(late_lines) if "lvf_24[0] = m_state.p" in line)
        self.assertIn("lvf_1[0] = m_state.p", early_text)
        self.assertLess(commit_index, mfp_index)

    def test_overlapping_pending_efu_is_rejected(self):
        block = [pair(0x0200 + i * 8, NOP_LOWER) for i in range(24)]
        block[0] = pair(0x0200, ERLENG)
        block[23] = pair(0x0200 + 23 * 8, ERLENG)
        self.assertIsNone(compile_vu1.emit_static_block_fn(0x0200, block, CODE_SIZE))


if __name__ == "__main__":
    unittest.main()
