"""Validate a local VU1 capture and count executed pairs and contiguous runs."""
import argparse
from collections import Counter, defaultdict
import hashlib
import json
from pathlib import Path
from struct import iter_unpack

from run_report import MENU, SCREEN, read_lines


MICRO_SIZE = 16 * 1024
PAIR_SIZE = 8


def read_samples(run):
    entered_menu = False
    previous_signature = None
    for line_number, line in read_lines(run / "stdout.log"):
        if MENU in line:
            entered_menu = True
        if not entered_menu:
            continue
        screen = SCREEN.search(line)
        if screen and screen[1] != "MainMenu.fng":
            break
        if line.startswith("[verify:vu1] "):
            previous_signature = line_number
            continue
        if line.startswith("[capture:vu1] "):
            if previous_signature is None:
                raise ValueError(f"Missing interpreter signature for stdout line {line_number}")
            sample = {name: int(value, 16 if name == "entry" else 10)
                      for name, value in (part.split("=", 1) for part in line.split()[1:])}
            sample.update(stdout_line=line_number, signature_line=previous_signature)
            yield sample
            previous_signature = None


def summarize_program(traces):
    pcs, jumps, runs = Counter(), Counter(), Counter()
    leaders = {0}
    for _, path in traces:
        pcs.update(path)
        for previous, current in zip(path, path[1:]):
            expected = (previous + PAIR_SIZE) % MICRO_SIZE
            if current != expected:
                jumps[previous, current] += 1
                leaders.update((current, expected))

    for _, path in traces:
        if not path:
            continue
        block_start = previous = path[0]
        for current in path[1:]:
            if current != previous + PAIR_SIZE or current in leaders:
                runs[block_start, previous] += 1
                block_start = current
            previous = current
        runs[block_start, previous] += 1

    def tracked_pairs(item):
        (start, end), visits = item
        return visits * ((end - start) // PAIR_SIZE + 1)

    return {
        "samples": len(traces),
        "generations": len({sample["generation"] for sample, _ in traces}),
        "contexts": len({(sample["top"], sample["itop"]) for sample, _ in traces}),
        "recorded_pairs": sum(pcs.values()),
        "truncated_samples": sum(sample["count"] < sample["issued"] for sample, _ in traces),
        "top_pc": [{"pc": f"0x{pc:04X}", "issues": count} for pc, count in pcs.most_common(10)],
        "top_jumps": [
            {"from": f"0x{start:04X}", "to": f"0x{end:04X}", "count": count}
            for (start, end), count in jumps.most_common(10)
        ],
        "top_runs": [
            {"start": f"0x{start:04X}", "last": f"0x{end:04X}", "visits": visits,
             "issues": tracked_pairs(((start, end), visits))}
            for (start, end), visits in sorted(runs.items(), key=tracked_pairs, reverse=True)[:10]
        ],
        "first_stdout_line": traces[0][0]["stdout_line"],
        "first_signature_line": traces[0][0]["signature_line"],
        "last_stdout_line": traces[-1][0]["stdout_line"],
    }


def summarize(run):
    traces = defaultdict(list)
    raw = (run / "vu1" / "issued-pcs.bin").read_bytes()
    previous_end = 0
    for sample in read_samples(run):
        offset = sample["offset"]
        count = sample["count"]
        end = offset + 2 * count
        if not (previous_end <= offset <= end <= len(raw) and offset % 2 == 0
                and 0 <= count <= sample["issued"] and sample["program"] > 0):
            raise ValueError(f"Invalid PC data reference at stdout line {sample['stdout_line']}")
        path = tuple(pc for (pc,) in iter_unpack("<H", raw[offset:end]))
        if any(pc >= MICRO_SIZE or pc % PAIR_SIZE for pc in path):
            raise ValueError(f"Invalid issued PC at stdout line {sample['stdout_line']}")
        traces[sample["program"]].append((sample, path))
        previous_end = end

    if not traces:
        raise ValueError("No VU1 capture samples after the MainMenu.fng marker")

    programs = []
    for program_id, samples in sorted(traces.items()):
        code = (run / "vu1" / f"program-{program_id}.bin").read_bytes()
        if len(code) != MICRO_SIZE:
            raise ValueError(f"Program {program_id} has {len(code)} bytes, expected {MICRO_SIZE}")
        programs.append({"id": program_id, "sha256": hashlib.sha256(code).hexdigest(),
                         **summarize_program(samples)})
    return {"scene": "MainMenu.fng", "programs": programs}


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("run_dir", type=Path)
    args = cli.parse_args()
    try:
        report = summarize(args.run_dir)
        out = args.run_dir / "vu1-summary.json"
        out.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    except (OSError, ValueError, KeyError) as error:
        cli.exit(1, f"{error}\n")
    print(out)


if __name__ == "__main__":
    main()
