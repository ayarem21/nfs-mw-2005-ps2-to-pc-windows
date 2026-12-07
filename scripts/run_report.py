#!/usr/bin/env python3
"""Archive a timed port run and summarize the evidence in its logs."""
import argparse
from collections import Counter
from datetime import datetime, timezone
import hashlib
import json
import os
from pathlib import Path
import platform
import re
import subprocess
import sys
import time
from uuid import uuid4


MENU = "[perf:menu] MainMenu.fng ready"
SCREEN = re.compile(r"\[nfsmw-feng\].* \(OpenScreen\).* screen='([^']+)'")
TAG = re.compile(r"\[([\w:-]+)\]")
PATTERNS = {
    "present": re.compile(
        r"\[perf:present\] ([\d.]+)s: displays=(\d+) changed=(\d+)"
        r"(?: new=(\d+) repeats=(\d+) skipped=(\d+) untracked=(\d+) even=(\d+) odd=(\d+))?"
    ),
    "vu1": re.compile(r"\[perf:vu1\] ([\d.]+) ms in ([\d.]+) s"),
    "gs": re.compile(r"\[perf:gs\] ([\d.]+) ms raster .* in ([\d.]+) s"),
    "ee_frame": re.compile(r"\[perf:ee-frame\] (\d+) f in ([\d.]+)s"),
}
MAIN_MENU_FLAGS = ("NFSMW_DIAG", "NFSMW_DIAG_MEM", "NFSMW_DUMP_FRAMES", "NFSMW_VU1_VERIFY_TRACE")


GS_PARALLEL_RE = re.compile(r"\[gs-parallel\]\s+Initialized paraLLEl-GS on\s+(.+)")
STDERR_LEVEL_RE = re.compile(r"^\[(ERROR|WARN|INFO)\]:", re.I)


def percentile(values, q):
    if not values:
        return None
    s = sorted(values)
    pos = (len(s) - 1) * q
    lo = int(pos)
    hi = min(lo + 1, len(s) - 1)
    frac = pos - lo
    return round(s[lo] + (s[hi] - s[lo]) * frac, 3)


def utc_now():
    return datetime.now(timezone.utc)


def identity(path):
    with path.open("rb") as stream:
        return {"path": str(path.resolve()), "sha256": hashlib.file_digest(stream, "sha256").hexdigest()}


def read_lines(path):
    with path.open("rb") as stream:
        prefix = stream.read(3)
    encoding = "utf-16" if prefix.startswith((b"\xff\xfe", b"\xfe\xff")) else "utf-8-sig"
    with path.open(encoding=encoding, errors="replace") as stream:
        yield from enumerate(stream, 1)


def parse_run(stdout, stderr, limit):
    tags = Counter()
    failures = []
    renderer = None
    gs_backend = None
    vulkan_device = None
    menu_line, exit_line, next_scene = None, None, None
    first_window = {}
    windows = {name: [] for name in PATTERNS}
    last_selected_line = None
    for number, line in read_lines(stdout):
        tags.update(TAG.findall(line))
        if len(failures) < 8 and re.search(r"\bpanic\b|\bfatal\b|guest-branch:missing-target", line, re.I):
            failures.append({"line": number, "text": line.strip()[:240]})
        if renderer is None and "> Renderer:" in line:
            renderer = line.split("> Renderer:", 1)[1].strip()
        if vulkan_device is None:
            gs_m = GS_PARALLEL_RE.search(line)
            if gs_m:
                gs_backend = "GSParallelBackend"
                vulkan_device = gs_m.group(1).strip()
        if menu_line is None:
            if MENU in line:
                menu_line = number
            continue
        screen = SCREEN.search(line)
        if screen and screen[1] != "MainMenu.fng" and exit_line is None:
            exit_line, next_scene = number, screen[1]
        if exit_line is not None or last_selected_line is not None:
            continue
        for name, pattern in PATTERNS.items():
            match = pattern.search(line)
            if not match:
                continue
            if name not in first_window:
                first_window[name] = number
                break
            values = [
                None if value is None else float(value) if "." in value else int(value)
                for value in match.groups()
            ]
            windows[name].append((number, values))
            if name == "present" and limit is not None and len(windows[name]) == limit:
                last_selected_line = number
            break

    completed_frames = None
    result = {"windows": {}}
    for name, samples in windows.items():
        if not samples:
            continue
        columns = list(zip(*(values for _, values in samples)))
        scales = {"present": ("seconds", "displays", "pixel_changes"),
                  "vu1": ("time_ms", "seconds"), "gs": ("raster_ms", "seconds"),
                  "ee_frame": ("iterations", "seconds")}
        totals = dict(zip(scales[name], (round(sum(values), 6) for values in columns[:len(scales[name])])))
        if name == "present" and all(value is not None for value in columns[3]):
            fields = ("completed_game_frames", "repeated_frames", "skipped_frame_ids",
                      "untracked_displays", "even_field_displays", "odd_field_displays")
            totals.update(zip(fields, (sum(values) for values in columns[3:])))
            completed_frames = totals["completed_game_frames"]
        result["windows"][name] = {
            "count": len(samples), "first_line": samples[0][0], "last_line": samples[-1][0], **totals,
        }
        if name == "present" and len(samples) >= 2 and all(v[3] is not None and v[0] > 0 for _, v in samples):
            rates = [v[3] / v[0] for _, v in samples]
            result["windows"][name]["new_id_rate_percentiles"] = {
                "p50": percentile(rates, 0.50),
                "p95": percentile(rates, 0.95),
                "p99": percentile(rates, 0.99),
            }
        elif name == "vu1" and len(samples) >= 2 and all(v[1] > 0 for _, v in samples):
            rates = [v[0] / v[1] for _, v in samples]
            result["windows"][name]["ms_per_sec_percentiles"] = {
                "p50": percentile(rates, 0.50),
                "p95": percentile(rates, 0.95),
                "p99": percentile(rates, 0.99),
            }
        elif name == "ee_frame" and len(samples) >= 2 and all(v[1] > 0 for _, v in samples):
            rates = [v[0] / v[1] for _, v in samples]
            result["windows"][name]["iter_per_sec_percentiles"] = {
                "p50": percentile(rates, 0.50),
                "p95": percentile(rates, 0.95),
                "p99": percentile(rates, 0.99),
            }

    common_range = None
    if len(result["windows"]) >= 2:
        c_start = max(w["first_line"] for w in result["windows"].values())
        c_end = min(w["last_line"] for w in result["windows"].values())
        if c_start <= c_end:
            common_range = {"start_line": c_start, "end_line": c_end}

    unreliable_attribution = False
    p_win = result["windows"].get("present")
    v_win = result["windows"].get("vu1")
    if completed_frames is None or not p_win or p_win["count"] < 2:
        unreliable_attribution = True
    elif v_win and p_win["seconds"] > 0:
        if abs(v_win["seconds"] - p_win["seconds"]) / p_win["seconds"] > 0.15:
            unreliable_attribution = True

    stderr_lines, stderr_samples = None, []
    stderr_severity = {"error": 0, "warn": 0, "info": 0, "other": 0}
    if stderr is not None:
        stderr_lines = 0
        for number, line in read_lines(stderr):
            stripped = line.strip()
            if stripped:
                stderr_lines += 1
                lvl = STDERR_LEVEL_RE.match(stripped)
                if lvl:
                    stderr_severity[lvl.group(1).lower()] += 1
                elif "fatal" in stripped.lower() or "error" in stripped.lower():
                    stderr_severity["error"] += 1
                else:
                    stderr_severity["other"] += 1
                if len(stderr_samples) < 8:
                    stderr_samples.append({"line": number, "text": stripped[:240]})
    return {
        "scene": "MainMenu.fng", "menu_ready_line": menu_line, "scene_boundary_line": exit_line,
        "next_open_screen": next_scene, "renderer": renderer,
        "gs_backend": gs_backend, "vulkan_device": vulkan_device,
        "first_window_omitted": first_window,
        "common_range": common_range,
        "unreliable_attribution": unreliable_attribution,
        "requested_present_windows": limit,
        "completed_game_frames": completed_frames,
        "stderr_nonempty_lines": stderr_lines,
        "stderr_severity": stderr_severity if stderr is not None else None,
        "stderr_samples": stderr_samples,
        "notable_stdout": failures, "top_tags": dict(tags.most_common(12)), **result,
    }


def write_json(path, payload):
    path.write_text(json.dumps(payload, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


def write_report(out, stdout, stderr, limit, manifest=None):
    report = parse_run(stdout, stderr, limit)
    report.update(stdout=str(stdout.resolve()), stderr=str(stderr.resolve()) if stderr else None,
                  run_manifest=manifest)
    out.mkdir(parents=True, exist_ok=True)
    write_json(out / "report.json", report)
    mode = manifest.get("termination", "невідомо") if manifest else "історичний лог"
    if manifest and manifest.get("exit_code") is not None:
        mode += f' (код {manifest["exit_code"]})'
    lines = ["# Контрольний прогін MainMenu.fng", "", f"Завершення — {mode}."]
    if report["menu_ready_line"] is not None:
        lines.append(f'Меню готове на рядку {report["menu_ready_line"]} stdout.')
    else:
        lines.append("У stdout немає мітки готовності меню.")
    if report["scene_boundary_line"] is not None:
        lines.append(f'Перший OpenScreen іншого екрана — {report["next_open_screen"]} '
                     f'на рядку {report["scene_boundary_line"]}.')
    present = report["windows"].get("present")
    if present:
        lines.append(
            f'За {present["count"]} вікон ({present["seconds"]:.3f} с) — '
            f'{present["displays"]} викликів показу та {present["pixel_changes"]} змін пікселів.'
        )
    elif report["menu_ready_line"] is not None:
        lines.append("Після пропуску першого інтервалу немає вікон показу.")
    if report["completed_game_frames"] is None:
        lines.append("Кількість нових завершених кадрів за цим форматом логу невідома.")
    else:
        frames = report["completed_game_frames"]
        tracked = present["displays"] - present["untracked_displays"]
        rate = f' ({frames / present["seconds"]:.3f} ID/с)' if tracked and present["seconds"] else ""
        lines.append(
            f'Показано {frames} нових ID{rate}, '
            f'повторів {present["repeated_frames"]}, пропущених ID {present["skipped_frame_ids"]}, '
            f'показів без ID {present["untracked_displays"]}. '
            f'Показів з ID та парним полем {present["even_field_displays"]}, '
            f'із непарним {present["odd_field_displays"]}.'
        )
        if not tracked:
            lines.append("Усі покази залишилися без ідентифікатора, тому FPS не виміряно.")
    for name, label, measurement, unit in (
        ("vu1", "VU1", "time_ms", "мс"), ("gs", "GS raster", "raster_ms", "мс"),
        ("ee_frame", "EE frame", "iterations", "ітерацій"),
    ):
        if name in report["windows"]:
            sample = report["windows"][name]
            lines.append(f'{label} — {sample[measurement]} {unit} за {sample["seconds"]:.3f} с.')
    if len(report["windows"]) > 1:
        lines.append("Профілі мають окремі межі вікон. Час VU1, GS та EE може перекриватися.")
    if report["renderer"]:
        lines.append(f'Рендерер — {report["renderer"]}.')
    if report.get("gs_backend") or report.get("vulkan_device"):
        lines.append(f'GS backend — {report.get("gs_backend") or "невідомо"} ({report.get("vulkan_device") or "невідомо"}).')
    if present and "new_id_rate_percentiles" in present:
        pct = present["new_id_rate_percentiles"]
        lines.append(f'ID/с по вікнах — p50={pct["p50"]}, p95={pct["p95"]}, p99={pct["p99"]}.')
    if report.get("common_range"):
        cr = report["common_range"]
        lines.append(f'Спільний діапазон рядків — {cr["start_line"]}..{cr["end_line"]} (unreliable_attribution={report.get("unreliable_attribution")}).')
    if report["stderr_nonempty_lines"] is not None:
        sev = report.get("stderr_severity") or {}
        lines.append(
            f'Непорожніх рядків stderr — {report["stderr_nonempty_lines"]} '
            f'(error={sev.get("error", 0)}, warn={sev.get("warn", 0)}, info={sev.get("info", 0)}, other={sev.get("other", 0)}).'
        )
    lines.extend(["", "Сирі логи, координати й параметри запуску наведені в report.json."])
    (out / "summary.md").write_text("\n".join(lines) + "\n", encoding="utf-8")
    return out / "summary.md"


def capture(args):
    exe, elf = args.exe.resolve(strict=True), args.elf.resolve(strict=True)
    directory = args.logs / "runs" / (utc_now().strftime("%Y%m%dT%H%M%SZ") + "-" + uuid4().hex[:8])
    directory.mkdir(parents=True)
    temporary = directory / "temp"
    temporary.mkdir()
    env = os.environ.copy()
    env.update(TEMP=str(temporary.resolve()), TMP=str(temporary.resolve()))
    env.pop("NFSMW_VU1_CAPTURE_DIR", None)
    if args.vu1_capture:
        vu1_capture = directory / "vu1"
        vu1_capture.mkdir()
        env["NFSMW_VU1_CAPTURE_DIR"] = str(vu1_capture.resolve())
    if args.game_dir:
        env["NFSMW_GAME_DIR"] = str(args.game_dir.resolve())
    if args.main_menu:
        for flag in MAIN_MENU_FLAGS:
            env.pop(flag, None)
        env.update(NFSMW_PERF="1", NFSMW_BENCH_MAIN_MENU="1")
    if args.diag:
        env["NFSMW_DIAG"] = "1"

    build_config = exe.parent.parent / "CMakeCache.txt"
    build_type = None
    if build_config.is_file():
        for line in build_config.read_text(encoding="utf-8", errors="replace").splitlines():
            if line.startswith("CMAKE_BUILD_TYPE:STRING="):
                build_type = line.partition("=")[2] or None
                break
    manifest = {
        "started_utc": utc_now().isoformat(), "requested_seconds": args.seconds,
        "scenario": "main_menu" if args.main_menu else "manual",
        "exe": identity(exe), "elf": identity(elf), "game_dir": env.get("NFSMW_GAME_DIR"),
        "arguments": args.game_args, "cmake_build_type": build_type,
        "system": platform.platform(), "cpu": env.get("PROCESSOR_IDENTIFIER"),
        "flags": {name: value for name, value in sorted(env.items())
                  if name.startswith(("NFSMW_", "PS2RECOMP_"))},
        "termination": "starting", "exit_code": None,
    }
    manifest_path = directory / "manifest.json"
    write_json(manifest_path, manifest)
    stdout, stderr = directory / "stdout.log", directory / "stderr.log"
    begin = time.monotonic()
    try:
        with stdout.open("wb") as out, stderr.open("wb") as err, subprocess.Popen(
            [str(exe), str(elf), *args.game_args], cwd=exe.parent,
            env=env, stdout=out, stderr=err,
        ) as child:
            try:
                manifest["exit_code"] = child.wait(timeout=args.seconds)
                manifest["termination"] = "process_exit"
            except subprocess.TimeoutExpired:
                child.kill()
                child.wait()
                manifest["termination"] = "time_limit"
            except KeyboardInterrupt:
                child.kill()
                child.wait()
                manifest["termination"] = "interrupted"
                raise
    except OSError as error:
        manifest.update(termination="launch_error", error=str(error))
        raise
    finally:
        manifest["elapsed_seconds"] = round(time.monotonic() - begin, 3)
        manifest["ended_utc"] = utc_now().isoformat()
        manifest["logs"] = {path.name: identity(path)["sha256"]
                            for path in (stdout, stderr) if path.is_file()}
        write_json(manifest_path, manifest)
        if stdout.is_file() and stderr.is_file():
            print(write_report(directory, stdout, stderr, None, manifest))
    return 0 if manifest["termination"] == "time_limit" else manifest["exit_code"]


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    commands = cli.add_subparsers(dest="command", required=True)
    record = commands.add_parser("capture")
    for name in ("exe", "elf", "logs"):
        record.add_argument("--" + name, type=Path, required=True)
    record.add_argument("--game-dir", type=Path)
    record.add_argument("--seconds", type=int, required=True)
    record.add_argument("--main-menu", action="store_true")
    record.add_argument("--diag", action="store_true")
    record.add_argument("--vu1-capture", action="store_true")
    record.add_argument("game_args", nargs=argparse.REMAINDER)

    report = commands.add_parser("report")
    source = report.add_mutually_exclusive_group(required=True)
    source.add_argument("--run-dir", type=Path)
    source.add_argument("--stdout", type=Path)
    report.add_argument("--stderr", type=Path)
    report.add_argument("--out", type=Path)
    report.add_argument("--windows", type=int)
    args = cli.parse_args()
    if args.command == "capture":
        if args.seconds <= 0 or (args.main_menu and args.diag):
            cli.error("Capture needs a positive duration. --main-menu and --diag are mutually exclusive.")
        if args.game_args[:1] == ["--"]:
            args.game_args = args.game_args[1:]
        return capture(args)

    if args.windows is not None and args.windows <= 0:
        cli.error("--windows must be positive")
    if args.run_dir:
        if args.stderr:
            cli.error("--run-dir already selects stderr.log")
        stdout, stderr = args.run_dir / "stdout.log", args.run_dir / "stderr.log"
        manifest = json.loads((args.run_dir / "manifest.json").read_text(encoding="utf-8"))
        out = args.out or args.run_dir
    else:
        if not args.out:
            cli.error("--stdout requires --out")
        stdout, stderr, manifest, out = args.stdout, args.stderr, None, args.out
    print(write_report(out, stdout, stderr, args.windows, manifest))
    return 0


if __name__ == "__main__":
    sys.exit(main())

