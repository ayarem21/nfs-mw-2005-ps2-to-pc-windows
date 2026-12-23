# ==============================================================================
# Need for Speed: Most Wanted - Pipeline de compilacion del port
# ==============================================================================
param(
    [switch]$Trazas,
    [switch]$ForceRebuild
)
$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'common.ps1')

Enter-VsEnvironment

$elf  = Get-NfsElf
$work = Get-NfsWorkDir
New-Item -ItemType Directory -Force -Path $work | Out-Null
$rec  = Join-Path $work 'PS2Recomp'
$gen  = Join-Path $work 'generado'
$bld  = Join-Path $rec 'out\build'

$template  = Join-Path $RepoRoot 'config\recomp.template.toml'
$funcmap   = Join-Path $RepoRoot 'config\funcmap.csv'
$overrides = Join-Path $RepoRoot 'src\nfs_overrides.cpp'

$cmake = Get-NativeCMake
$ninja = Get-NativeNinja
$git   = Get-NativeGit

function Run([string]$exe, [string[]]$a) {
    Write-Host ">> $exe $($a -join ' ')" -ForegroundColor DarkGray
    & $exe @a
    if ($LASTEXITCODE -ne 0) { throw "Execution failed ($LASTEXITCODE): $exe" }
}

function Step([string]$msg) { 
    Write-Host "`n==== [$(Get-Date -Format HH:mm:ss)] $msg ====" -ForegroundColor Cyan 
}

Step 'Checking tools'
Write-Host "ELF:     $elf"
Write-Host "WorkDir: $work"
Run $git @('--version'); Run $cmake @('--version'); Run $ninja @('--version')

if (-not (Test-Path -LiteralPath (Join-Path $rec 'CMakeLists.txt'))) {
    Step 'Preparing PS2Recomp repository'
    if (Test-Path -LiteralPath $LocalPS2Recomp) {
        Write-Host "Copying PS2Recomp from: $LocalPS2Recomp"
        Copy-Item -LiteralPath $LocalPS2Recomp -Destination $rec -Recurse -Force
    } else {
        Write-Host "Cloning PS2Recomp: $PS2RecompUrl"
        Run $git @('clone', $PS2RecompUrl, $rec)
    }
}

$recHead = (& $git -C $rec rev-parse HEAD 2>$null)
if ($LASTEXITCODE -ne 0 -or -not $recHead) {
    throw "Failed to determine PS2Recomp git HEAD in $rec"
}
$recHead = $recHead.Trim()
if ($recHead -ne $PS2RecompCommit) {
    throw "PS2Recomp HEAD mismatch: expected $PS2RecompCommit, got $recHead in $rec"
}
Write-Host "PS2Recomp HEAD verified: $recHead" -ForegroundColor Green

Push-Location $rec
$patchesDir = Join-Path $RepoRoot 'patches'
if (Test-Path $patchesDir) {
    $orderedPatchNames = @(
        'ps2recomp-fast-link.patch',
        'ps2recomp-incremental-codegen.patch',
        'ps2recomp-disc-layout.patch',
        'ps2recomp-vfs-stdio.patch',
        'ps2recomp-vif1-image-stream.patch',
        'ps2recomp-mmi-shuffle.patch',
        'ps2recomp-isa-and-runtime-fixes.patch',
        'ps2recomp-ram-128mb.patch',
        'ps2recomp-cop0-count.patch',
        'ps2recomp-sparse-function-table.patch',
        'ps2recomp-video-standard-vblank.patch',
        'ps2recomp-window-present-profile.patch',
        'ps2recomp-gs-committed-frame-packet.patch',
        'ps2recomp-vu1-lower-jr-hazard.patch',
        'ps2recomp-vu1-interpreter-base.patch',
        'ps2recomp-vu1-hot-blocks-menu.patch',
        'ps2recomp-dma-perf-profile.patch',
        'ps2recomp-vu1-aot-menu.patch',
        'ps2recomp-vif1-direct-profile.patch',
        'ps2recomp-gs-parallel-backend.patch',
        'ps2recomp-gs-remove-cpu-hist.patch',
        'ps2recomp-gs-presentation-request.patch',
        'ps2recomp-gs-gpu-only-cleanup.patch',
        'ps2recomp-gs-test-shared-instance.patch',
        'ps2recomp-gs-pal-smode1.patch',
        'ps2recomp-gs-upload-chunking.patch',
        'ps2recomp-gs-replay-register-state.patch',
        'ps2recomp-vif1-imt-path3-eop.patch',
        'ps2recomp-host-scanout-opaque-alpha.patch',
        'ps2recomp-vu1-jit.patch',
        'ps2recomp-gs-readback-ring.patch',
        'ps2recomp-r8-ee-guest-deadlines.patch',
        'ps2recomp-gs-async-flip-refresh.patch',
        'ps2recomp-gs-async-buffer-pool.patch',
        'ps2recomp-pal-window-pacing.patch',
        'ps2recomp-stack-safety.patch',
        'ps2recomp-r5900-fpu-cvt-ws.patch',
        'ps2recomp-snddrv-vblank-tick.patch',
        'ps2recomp-r5900-dynamic-interp.patch'
    )
    $patches = $orderedPatchNames | ForEach-Object {
        $p = Join-Path $patchesDir $_
        if (-not (Test-Path -LiteralPath $p)) {
            throw "Required patch missing: $p"
        }
        Get-Item -LiteralPath $p
    }
    $extraPatches = Get-ChildItem -Path $patchesDir -Filter '*.patch' -File |
        Where-Object { $_.Name -notin $orderedPatchNames }
    if ($extraPatches) {
        $names = ($extraPatches | Select-Object -ExpandProperty Name) -join ', '
        throw "Unordered patch(es) in patches/: $names. Add them explicitly to compilar.ps1."
    }

    $appliedMarker = Join-Path $rec '.nfsmw_applied_patches'
    $appliedSet = @{}
    if (Test-Path -LiteralPath $appliedMarker) {
        Get-Content -LiteralPath $appliedMarker | ForEach-Object {
            if ($_ -and $_.Trim()) {
                $entry = $_.Trim() -split '\s+', 2
                if ($entry.Count -ne 2 -or $entry[1] -notmatch '^[0-9a-fA-F]{64}$') {
                    throw "Legacy or invalid patch marker in $appliedMarker. Use a fresh isolated PS2Recomp tree; patch names alone do not prove which content was applied."
                }
                $appliedSet[$entry[0]] = $entry[1].ToLowerInvariant()
            }
        }
    }
    $obsoleteMarkers = @($appliedSet.Keys | Where-Object { $_ -notin $orderedPatchNames })
    if ($obsoleteMarkers.Count -gt 0) {
        throw "Prepared tree records patches no longer in the pipeline: $($obsoleteMarkers -join ', '). Use a fresh isolated PS2Recomp tree."
    }

    $oldPref = $ErrorActionPreference
    $ErrorActionPreference = 'SilentlyContinue'
    foreach ($patch in $patches) {
        $patchHash = (Get-FileHash -LiteralPath $patch.FullName -Algorithm SHA256).Hash.ToLowerInvariant()
        if ($appliedSet.ContainsKey($patch.Name)) {
            if ($appliedSet[$patch.Name] -ne $patchHash) {
                throw "Patch content changed since it was recorded: $($patch.Name). Use a fresh isolated PS2Recomp tree."
            }
            Write-Host "Patch already applied (recorded): $($patch.Name)"
            continue
        }

        $revOut = & $git apply --check --reverse --ignore-whitespace $patch.FullName 2>&1
        if ($LASTEXITCODE -eq 0) {
            Write-Host "Patch already applied: $($patch.Name)"
            Add-Content -LiteralPath $appliedMarker -Value "$($patch.Name) $patchHash"
            continue
        }

        $fwdOut = & $git apply --check --ignore-whitespace $patch.FullName 2>&1
        if ($LASTEXITCODE -eq 0) {
            Write-Host "Applying patch: $($patch.Name)"
            & $git apply --ignore-whitespace --verbose $patch.FullName
            if ($LASTEXITCODE -ne 0) {
                $ErrorActionPreference = $oldPref
                throw "Failed to apply $($patch.Name) (exit $LASTEXITCODE)"
            }
            Add-Content -LiteralPath $appliedMarker -Value "$($patch.Name) $patchHash"
        } else {
            $ErrorActionPreference = $oldPref
            $fwdDiag = ($fwdOut | Select-Object -First 8) -join "`n"
            $revDiag = ($revOut | Select-Object -First 4) -join "`n"
            throw "Patch neither applies cleanly nor reverses cleanly: $($patch.Name)`nForward check:`n$fwdDiag`nReverse check:`n$revDiag"
        }
    }
    $ErrorActionPreference = $oldPref
}
Pop-Location

$cm = Join-Path $rec 'ps2xRuntime\CMakeLists.txt'
if (Test-Path $cm) {
    if (-not (Select-String -LiteralPath $cm -Pattern 'NFSMW-Port include' -Quiet)) {
        Add-Content -LiteralPath $cm "`n# NFSMW-Port include`ntarget_include_directories(ps2EntryRunner PRIVATE `${CMAKE_CURRENT_SOURCE_DIR}/src/runner)"
    }
    if (-not (Select-String -LiteralPath $cm -Pattern 'SKIP_UNITY_BUILD_INCLUSION' -Quiet)) {
        Add-Content -LiteralPath $cm "`n# NFSMW-Port fast iteration`nset_source_files_properties(`${CMAKE_CURRENT_SOURCE_DIR}/src/runner/nfs_overrides.cpp PROPERTIES SKIP_UNITY_BUILD_INCLUSION ON)"
    }
}

$rm = Join-Path $rec 'ps2xRuntime\cmake\ReleaseMode.cmake'
if (Test-Path -LiteralPath $rm) {
    $t = Get-Content -LiteralPath $rm -Raw
    $t2 = $t -replace '(?m)^\s*/GL\b.*\r?\n', '' `
             -replace '(?m)^\s*/LTCG\b.*\r?\n', '' `
             -replace '/OPT:ICF', '/OPT:NOICF' `
             -replace 'set_property\(TARGET \$\{TargetName\} PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE\)', '# IPO deactivated (NFSMW-Port)'
    if ($t2 -ne $t) { Set-Content -LiteralPath $rm -Value $t2 -NoNewline; Write-Host 'ReleaseMode.cmake: LTCG/GL disabled' -ForegroundColor Green }
}

$parallelGsRoot  = Get-ParallelGSDir
$parallelGsBuild = Join-Path $parallelGsRoot 'build-md'
if (-not (Test-Path -LiteralPath (Join-Path $parallelGsBuild 'gs\parallel-gs.lib'))) {
    if (Test-Path -LiteralPath (Join-Path $parallelGsRoot 'CMakeLists.txt')) {
        Step 'Building paraLLEl-GS dependency (/MD, standalone)'
        $pgsHead = (& $git -C $parallelGsRoot rev-parse HEAD 2>$null)
        if ($pgsHead) {
            Write-Host "paraLLEl-GS HEAD: $($pgsHead.Trim()) (pinned: $ParallelGSCommit)"
        }
        Run $cmake @('-S', $parallelGsRoot, '-B', $parallelGsBuild, '-G', 'Ninja',
                     '-DCMAKE_BUILD_TYPE=Release',
                     '-DPARALLEL_GS_STANDALONE=ON',
                     '-DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded$<$<CONFIG:Debug>:Debug>DLL')
        Run $cmake @('--build', $parallelGsBuild, '--target', 'parallel-gs')
    } else {
        throw "paraLLEl-GS not found at $parallelGsRoot and no build-md\gs\parallel-gs.lib present."
    }
}

Step 'CMake Configuration'
$cacheFile = Join-Path $bld 'CMakeCache.txt'
if (Test-Path -LiteralPath $cacheFile) {
    $cacheContent = Get-Content -LiteralPath $cacheFile -Raw
    if ($cacheContent -match 'E:/nfsport' -or $cacheContent -match 'E:\\nfsport') {
        Write-Host 'Cleaning outdated build cache...' -ForegroundColor Yellow
        Remove-Item -LiteralPath $bld -Recurse -Force
    }
}
$logsEnabled = if ($Trazas) { 'ON' } else { 'OFF' }
$cacheMismatch = $false
if (Test-Path -LiteralPath $cacheFile) {
    $cacheContent = Get-Content -LiteralPath $cacheFile -Raw
    $rtMatch = $cacheContent -match "PS2X_ENABLE_RUNTIME_LOGS:BOOL=$logsEnabled\b"
    $agMatch = $cacheContent -match "PS2X_ENABLE_AGRESSIVE_LOGS:BOOL=$logsEnabled\b"
    $iopMatch = $cacheContent -match "PS2X_ENABLE_IOP_RPC_TRACE:BOOL=$logsEnabled\b"
    if (-not ($rtMatch -and $agMatch -and $iopMatch)) {
        $cacheMismatch = $true
        Write-Host "CMake cache log flags mismatch (Trazas=$Trazas -> $logsEnabled); reconfiguring..." -ForegroundColor Yellow
    }
}
$needConfigure = $ForceRebuild -or $cacheMismatch -or (-not (Test-Path -LiteralPath $cacheFile))
if ($needConfigure) {
    Run $cmake @('-S', $rec, '-B', $bld, '-G', 'Ninja',
                  '-DCMAKE_BUILD_TYPE=Release',
                  '-DCMAKE_INTERPROCEDURAL_OPTIMIZATION=OFF',
                  '-DCMAKE_POLICY_DEFAULT_CMP0141=NEW',
                  '-DCMAKE_MSVC_DEBUG_INFORMATION_FORMAT=Embedded',
                  "-DNFSMW_PARALLEL_GS_ROOT=$($parallelGsRoot -replace '\\', '/')",
                  "-DNFSMW_PARALLEL_GS_BUILD_DIR=$($parallelGsBuild -replace '\\', '/')",
                  "-DPS2X_ENABLE_RUNTIME_LOGS=$logsEnabled",
                  "-DPS2X_ENABLE_AGRESSIVE_LOGS=$logsEnabled",
                  "-DPS2X_ENABLE_IOP_RPC_TRACE=$logsEnabled",
                  '-DPS2X_ENABLE_RUNNER_UNITY_BUILD=ON',
                  '-DPS2X_ENABLE_RUNNER_PCH=ON')
} else {
    Write-Host 'CMake configuration is up-to-date.' -ForegroundColor Green
}

Step 'Building ps2_recomp'
$recompExe = Join-Path $bld 'ps2xRecomp\ps2_recomp.exe'
if (-not (Test-Path $recompExe)) {
    Run $cmake @('--build', $bld, '--target', 'ps2_recomp')
} else {
    Write-Host 'ps2_recomp is already built.' -ForegroundColor Green
}

Step 'Generating C++ code from SLES_538.57'
$regFunc = Join-Path $gen 'register_functions.cpp'
$needsRecomp = $ForceRebuild -or (-not (Test-Path $gen)) -or ((Get-ChildItem $gen).Count -eq 0) -or `
               (-not (Test-Path $regFunc)) -or `
               ((Get-Item $funcmap).LastWriteTimeUtc -gt (Get-Item $regFunc).LastWriteTimeUtc)

if ($needsRecomp) {
    New-Item -ItemType Directory -Force -Path $gen | Out-Null
    Get-ChildItem -LiteralPath $gen -Filter 'sub_*' -File | Remove-Item -Force -ErrorAction SilentlyContinue
    
    $fw = { param($p) $p -replace '\\', '/' }
    $elfWork = Join-Path $work 'SLES_538.57'
    $mapWork = Join-Path $work 'funcmap.csv'
    Copy-Item -LiteralPath $elf -Destination $elfWork -Force
    Copy-Item -LiteralPath $funcmap -Destination $mapWork -Force

    (Get-Content -LiteralPath $template -Raw) `
        -replace '@ELF@', (& $fw $elfWork) `
        -replace '@MAP@', (& $fw $mapWork) `
        -replace '@OUT@', ((& $fw $gen) + '/') |
        Set-Content -LiteralPath (Join-Path $work 'config.toml') -Encoding ASCII

    $recompExe = Get-ChildItem $bld -Recurse -Filter 'ps2_recomp.exe' | Select-Object -First 1
    Run $recompExe.FullName @((Join-Path $work 'config.toml')) | Select-Object -Last 10
    Write-Host "Generated C++ files count: $((Get-ChildItem $gen).Count)" -ForegroundColor Green
} else {
    Write-Host 'Generated code is already up-to-date with funcmap.csv.' -ForegroundColor Yellow
}

Step 'Syncing generated code & overrides into runtime'
$runner = Join-Path $rec 'ps2xRuntime\src\runner'
if (-not (Test-Path $runner)) { New-Item -ItemType Directory -Force -Path $runner | Out-Null }
if ($needsRecomp) {
    Get-ChildItem -LiteralPath $runner -Filter 'sub_*' -File | Remove-Item -Force -ErrorAction SilentlyContinue
}
robocopy $gen $runner *.cpp *.h /FFT /NJH /NJS /NDL /NC /NS /NP | Out-Null
Copy-Item -LiteralPath $overrides -Destination (Join-Path $runner 'nfs_overrides.cpp') -Force
Get-ChildItem -LiteralPath (Join-Path $RepoRoot 'src') -Filter '*.h' -File | Copy-Item -Destination $runner -Force

# NFSMW-Port: Ensure direct C++ callers of redirected functions route to nfs_overrides
$mutexRedirects = @(
    @{ File = 'sub_00490C50_0x490c50.cpp'; Func = 'sub_00490C50_0x490c50'; Override = 'override_sub_00490C50' },
    @{ File = 'sub_00490D38_0x490d38.cpp'; Func = 'sub_00490D38_0x490d38'; Override = 'override_sub_00490D38' },
    @{ File = 'sub_00490C30_0x490c30.cpp'; Func = 'sub_00490C30_0x490c30'; Override = 'override_sub_00490C30' },
    @{ File = 'sub_00490BE8_0x490be8.cpp'; Func = 'sub_00490BE8_0x490be8'; Override = 'override_sub_00490BE8' },
    @{ File = 'sub_00153E48_0x153e48.cpp'; Func = 'sub_00153E48_0x153e48'; Override = 'override_sub_00153E48' },
    @{ File = 'sub_00153F28_0x153f28.cpp'; Func = 'sub_00153F28_0x153f28'; Override = 'override_sub_00153F28' },
    @{ File = 'sub_0015A078_0x15a078.cpp'; Func = 'sub_0015A078_0x15a078'; Override = 'override_sub_0015A078' },
    @{ File = 'sub_0015AB48_0x15ab48.cpp'; Func = 'sub_0015AB48_0x15ab48'; Override = 'override_sub_0015AB48' },
    @{ File = 'sub_00161058_0x161058.cpp'; Func = 'sub_00161058_0x161058'; Override = 'override_sub_00161058' },
    @{ File = 'sub_00162500_0x162500.cpp'; Func = 'sub_00162500_0x162500'; Override = 'override_sub_00162500' },
    @{ File = 'sub_002BAEB8_0x2baeb8.cpp'; Func = 'sub_002BAEB8_0x2baeb8'; Override = 'override_sub_002BAEB8' }
)
foreach ($mr in $mutexRedirects) {
    $fPath = Join-Path $runner $mr.File
    if (Test-Path $fPath) {
        $stubContent = @"
#include "ps2_runtime.h"
#include "nfs_overrides.h"
void $($mr.Func)(uint8_t* rdram, R5900Context* ctx, PS2Runtime *runtime) {
    nfsmw::$($mr.Override)(rdram, ctx, runtime);
}
"@
        $existing = Get-Content -LiteralPath $fPath -Raw -ErrorAction SilentlyContinue
        if ($existing -ne ($stubContent + "`r`n") -and $existing -ne ($stubContent + "`n") -and $existing -ne $stubContent) {
            Set-Content -LiteralPath $fPath -Value $stubContent -Encoding UTF8
        }
    }
}

# NFSMW-Port: Ensure cleanly migrated overrides have unpatched generated C++ in $runner
foreach ($cleanFile in @('sub_00161210_0x161210.cpp', 'sub_0015A760_0x15a760.cpp')) {
    $srcPath = Join-Path $gen $cleanFile
    $dstPath = Join-Path $runner $cleanFile
    if ((Test-Path $srcPath) -and (Test-Path $dstPath)) {
        if ((Get-FileHash $srcPath).Hash -ne (Get-FileHash $dstPath).Hash) {
            Copy-Item $srcPath $dstPath -Force
        }
    }
}

Step 'Preparing VU1 AOT menu include'
$aotInc = Join-Path $rec 'ps2xRuntime\src\lib\vu\ps2_vu1_aot_menu.inc'
$aotBinCandidates = @(
    (Join-Path $work 'compiler-temp\program-1-menu.bin'),
    (Join-Path $work 'artifacts\program-1-menu.bin'),
    (Join-Path $RepoRoot 'config\program-1-menu.bin')
)
$aotBin = $aotBinCandidates | Where-Object { Test-Path -LiteralPath $_ } | Select-Object -First 1
if ($aotBin) {
    $compileVu1 = Join-Path $PSScriptRoot 'compile_vu1.py'
    $needsAotGen = $ForceRebuild -or (-not (Test-Path -LiteralPath $aotInc)) -or `
                   ((Get-Item -LiteralPath $compileVu1).LastWriteTimeUtc -gt (Get-Item -LiteralPath $aotInc).LastWriteTimeUtc) -or `
                   ((Get-Item -LiteralPath $aotBin).LastWriteTimeUtc -gt (Get-Item -LiteralPath $aotInc).LastWriteTimeUtc)
    if ($needsAotGen) {
        Run 'python' @('-B', $compileVu1, '--input', $aotBin, '--output', $aotInc)
    } else {
        Write-Host 'ps2_vu1_aot_menu.inc is up-to-date.' -ForegroundColor Green
    }
} elseif (-not (Test-Path -LiteralPath $aotInc)) {
    throw "Missing ps2_vu1_aot_menu.inc and no program-1-menu.bin found to generate it."
}

Step 'Compiling native PC executable'
Get-Process -Name 'ps2EntryRunner' -ErrorAction SilentlyContinue | Stop-Process -Force
if (-not (Test-Path (Join-Path $bld 'CMakeCache.txt'))) {
    Run $cmake @('-S', $rec, '-B', $bld)
}
Run $cmake @('--build', $bld, '--target', 'ps2EntryRunner')

$exe = Get-ChildItem $bld -Recurse -Filter 'ps2EntryRunner.exe' | Select-Object -First 1
Step "SUCCESS! Executable built: $($exe.FullName)"
