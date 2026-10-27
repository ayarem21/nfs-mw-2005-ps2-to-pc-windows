# Project Rules & Guidelines for Gemini (nfs-mw-pc)

All assistant interactions and project modifications within `nfs-mw-pc` must adhere to these directives:

## 1. Local Machine & Safety Overrides
- **Local Machine Overrides**: See `GEMINI.local.md` / `AGENTS.local.md` (git-ignored) for local environment safety rules, toolchain directories, and workstation-specific paths.
- **Workspace Boundary**: Never write or create files outside the active workspace directory without explicit permission. Working directories (`nfsport/`) must remain inside the workspace.
- **Shell Policy**: Use **PowerShell (`.ps1`) exclusively**. Do not use `cmd.exe` or `.bat`/`.cmd` files.
- **Git Push Protection**: Always require explicit user confirmation prior to executing `git push`.

## 2. Communication & Language Conventions
- **User Communication**: Converse and respond to the user in Ukrainian.
- **Documentation**: All `.md` markdown documentation files inside `nfs-mw-pc/` must be written entirely in English.
- **File Links**: Always output clickable GitHub-style markdown links using the `file:///` scheme and forward slashes (e.g. `[STATUS.md](file:///e:/recompile/ps2/need%20for%20speed%20most%20wanted/nfs-mw-pc/docs/STATUS.md)`).

## 3. Workflow & Reference Projects
- **Error Analysis**: Thoroughly investigate runtime console output and log files (`logs/ejecutar.log`, `logs/ejecutar_err.log`).
- **Reference Codebases**: Consult `god-of-war-recomp` (PS2Recomp runtime architecture), upstream `PS2Recomp`, and `E:\recompile\recompilation-examples` (`nfsmw-nx-main`, `nfsc-sw-main`, `nfsu2-sw-main`) for established patterns.
- **Targeted Edits**:
  - Implement game-specific overrides and hooks in `src/nfs_overrides.cpp`.
  - Format runtime/IOP/GS engine fixes as modular git patches in `patches/ps2recomp-*.patch`.
  - Document all findings and milestone progress in `docs/STATUS.md` and `docs/ROADMAP.md`.
- **Strict Copyright Separation**: Never commit game binary files (`*.iso`, `*.bin`, `*.bun`, `SLES_*`, `SYSTEM.CNF`, `NFS/`) or generated C++ files into version control.
