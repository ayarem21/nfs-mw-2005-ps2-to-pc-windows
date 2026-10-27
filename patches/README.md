# PS2Recomp Patches for Need for Speed: Most Wanted

This directory contains modular patches for `PS2Recomp` (runtime, IOP emulation, GS, timings, DMA buffers, etc.) that are applied during the build process.

## Patch Guidelines:
1. **One patch per topic/subsystem** (e.g., `ps2recomp-nfs-vblank.patch`, `ps2recomp-nfs-cdvd.patch`).
2. Patches are generated against the pinned PS2Recomp commit:
   ```cmd
   git -C PS2Recomp diff > patches\ps2recomp-xxx.patch
   ```
3. Patches are automatically applied in `scripts/compilar.ps1` via:
   ```cmd
   git -C PS2Recomp apply --ignore-whitespace patches\ps2recomp-xxx.patch
   ```
4. All code changes inside patches must be tagged with a comment: `// NFSMW-Port: <description>`.
