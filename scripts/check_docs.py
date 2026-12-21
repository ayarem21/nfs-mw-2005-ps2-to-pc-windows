#!/usr/bin/env python3
"""Перевірка актуальності CAPABILITIES.md відносно змін коду в git (0 токенів, <1 с)."""

from __future__ import annotations

import argparse
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

ANCHOR_RE = re.compile(
    r"<!--\s*doc-anchor:\s*domain=([^\s]+)\s+commit=([0-9a-fA-F]+)\s+paths=([^\s]+)\s*-->"
)


def find_git() -> str:
    for candidate in (
        r"D:\IDP\dependencies\Git\cmd\git.exe",
        shutil.which("git"),
        "git",
    ):
        if candidate and "msys2" not in candidate.lower() and (Path(candidate).exists() or shutil.which(candidate)):
            return candidate
    return "git"


def run_git(git_exe: str, repo_dir: Path, *args: str) -> tuple[int, str, str]:
    proc = subprocess.run(
        [git_exe, "-C", str(repo_dir), *args],
        capture_output=True,
        text=True,
        encoding="utf-8",
        errors="replace",
    )
    return proc.returncode, proc.stdout.strip(), proc.stderr.strip()


def main() -> int:
    parser = argparse.ArgumentParser(description="Перевірка свіжості документації nfs-mw-pc.")
    parser.add_argument("--warn-only", action="store_true", help="Повертати 0 навіть при застарілих якорях.")
    args = parser.parse_args()

    script_path = Path(__file__).resolve()
    repo_dir = script_path.parent.parent
    caps_path = repo_dir / "docs" / "CAPABILITIES.md"

    if not caps_path.exists():
        print(f"[ERROR] Не знайдено {caps_path}")
        return 1

    # Перевірка правила §1.6: у корені nfs-mw-pc/ з .md має бути лише README.md
    root_mds = [p.name for p in repo_dir.glob("*.md") if p.name.lower() != "readme.md"]
    if root_mds:
        print(f"[ERROR] Зайві .md у корені nfs-mw-pc/: {', '.join(root_mds)}")
        return 1

    git_exe = find_git()
    rc, head_sha, err = run_git(git_exe, repo_dir, "rev-parse", "--short", "HEAD")
    if rc != 0:
        print(f"[ERROR] git rev-parse HEAD failed: {err}")
        return 1

    content = caps_path.read_text(encoding="utf-8")
    anchors = ANCHOR_RE.findall(content)
    if not anchors:
        print("[ERROR] У CAPABILITIES.md не знайдено жодного doc-anchor.")
        return 1

    stale_count = 0
    for domain, commit_sha, paths_csv in anchors:
        paths = [p.strip() for p in paths_csv.split(",") if p.strip()]
        rc_cat, _, _ = run_git(git_exe, repo_dir, "cat-file", "-e", f"{commit_sha}^{{commit}}")
        if rc_cat != 0:
            print(f"[STALE] domain={domain}: коміт {commit_sha} не знайдено в історії (HEAD={head_sha})")
            stale_count += 1
            continue

        rc_diff, diff_out, diff_err = run_git(
            git_exe, repo_dir, "diff", "--name-only", f"{commit_sha}..HEAD", "--", *paths
        )
        if rc_diff != 0:
            print(f"[ERROR] git diff для {domain}: {diff_err}")
            stale_count += 1
            continue

        rc_wt, wt_out, _ = run_git(
            git_exe, repo_dir, "status", "--porcelain", "--", *paths
        )
        changed = [line for line in diff_out.splitlines() if line.strip()]
        dirty = [line.strip() for line in wt_out.splitlines() if line.strip()] if rc_wt == 0 else []

        if changed or dirty:
            stale_count += 1
            details = []
            if changed:
                details.append(f"committed since {commit_sha}: {', '.join(changed)}")
            if dirty:
                details.append(f"uncommitted: {', '.join(dirty)}")
            print(f"[STALE] domain={domain} (anchor={commit_sha}, HEAD={head_sha}) -> {'; '.join(details)}")
        else:
            print(f"[OK]    domain={domain} (anchor={commit_sha})")

    # Показати активні паки
    packs_dir = repo_dir / "docs" / "packs"
    active_packs = sorted(
        p.name for p in packs_dir.glob("pack-*.md") if p.is_file()
    ) if packs_dir.exists() else []
    print(f"[INFO]  Активні Change Packs: {', '.join(active_packs) if active_packs else '(немає)'}")

    if stale_count > 0:
        print(f"\n[FAIL] Знайдено {stale_count} застарілих доменів у CAPABILITIES.md.")
        return 0 if args.warn_only else 1

    print("\n[PASS] Усі домени CAPABILITIES.md синхронізовані з кодом.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
