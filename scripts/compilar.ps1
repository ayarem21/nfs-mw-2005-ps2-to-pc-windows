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
if (Test-Path 'D:\IDP\dependencies\Git\cmd') {
    $env:PATH = "D:\IDP\dependencies\Git\cmd;$env:PATH"
}
$git = if (Test-Path 'D:\IDP\dependencies\Git\cmd\git.exe') { 'D:\IDP\dependencies\Git\cmd\git.exe' } else { 'git' }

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

Push-Location $rec
$patchesDir = Join-Path $RepoRoot 'patches'
if (Test-Path $patchesDir) {
    $oldPref = $ErrorActionPreference
    $ErrorActionPreference = 'SilentlyContinue'
    foreach ($patch in (Get-ChildItem -Path $patchesDir -Filter '*.patch')) {
        $null = & $git apply --check --reverse --ignore-whitespace $patch.FullName 2>&1
        if ($LASTEXITCODE -eq 0) {
            Write-Host "Patch already applied: $($patch.Name)"
        } else {
            $null = & $git apply --check --ignore-whitespace $patch.FullName 2>&1
            if ($LASTEXITCODE -eq 0) {
                Write-Host "Applying patch: $($patch.Name)"
                & $git apply --ignore-whitespace --verbose $patch.FullName
            } else {
                Write-Host "Patch already active/merged: $($patch.Name)"
            }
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
$needConfigure = $ForceRebuild -or (-not (Test-Path -LiteralPath $cacheFile))
if ($needConfigure) {
    Run $cmake @('-S', $rec, '-B', $bld, '-G', 'Ninja', 
                  '-DCMAKE_BUILD_TYPE=Release', 
                  '-DCMAKE_INTERPROCEDURAL_OPTIMIZATION=OFF',
                  "-DPS2X_ENABLE_RUNTIME_LOGS=$logsEnabled",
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

# NFSMW-Port: Ensure direct C++ callers of mutex functions route to nfs_overrides
$mutexRedirects = @(
    @{ File = 'sub_00490C50_0x490c50.cpp'; Func = 'sub_00490C50_0x490c50'; Override = 'override_sub_00490C50' },
    @{ File = 'sub_00490D38_0x490d38.cpp'; Func = 'sub_00490D38_0x490d38'; Override = 'override_sub_00490D38' },
    @{ File = 'sub_00490C30_0x490c30.cpp'; Func = 'sub_00490C30_0x490c30'; Override = 'override_sub_00490C30' },
    @{ File = 'sub_00490BE8_0x490be8.cpp'; Func = 'sub_00490BE8_0x490be8'; Override = 'override_sub_00490BE8' }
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
        Set-Content -LiteralPath $fPath -Value $stubContent -Encoding UTF8
    }
}

# NFSMW-Port: Patch pool allocator free-list null pointer loops in sub_00161058 and sub_00161210
Copy-Item (Join-Path $gen 'sub_00161058_0x161058.cpp') (Join-Path $runner 'sub_00161058_0x161058.cpp') -Force
Copy-Item (Join-Path $gen 'sub_00161210_0x161210.cpp') (Join-Path $runner 'sub_00161210_0x161210.cpp') -Force
$poolFree = Join-Path $runner 'sub_00161058_0x161058.cpp'
if (Test-Path $poolFree) {
    $c = Get-Content -LiteralPath $poolFree -Raw
    $c = $c -replace 'const bool branch_taken_0x1610cc = \(GPR_U64\(ctx, 5\) == GPR_U64\(ctx, 7\)\);',
        'const bool branch_taken_0x1610cc = (GPR_U64(ctx, 5) == GPR_U64(ctx, 7) || GPR_U64(ctx, 5) == 0);'
    $c = $c -replace 'if \(branch_taken_0x1610cc\) \{(\r?\n)\s+ctx->pc = 0x161108u;',
        'if (branch_taken_0x1610cc) {$1            if (GPR_U32(ctx, 5) == 0) { uint32_t sAddr = GPR_U32(ctx, 16) + 4; SET_GPR_S32(ctx, 5, (int32_t)sAddr); WRITE32(sAddr, sAddr); WRITE32(sAddr + 4, sAddr); }$1            ctx->pc = 0x161108u;'
    $c = $c -replace 'const bool branch_taken_0x1610f0 = \(GPR_U64\(ctx, 5\) == GPR_U64\(ctx, 7\)\);',
        'const bool branch_taken_0x1610f0 = (GPR_U64(ctx, 5) == GPR_U64(ctx, 7) || GPR_U64(ctx, 5) == 0);'
    $c = $c -replace 'if \(branch_taken_0x1610f0\) \{(\r?\n)\s+ctx->pc = 0x161120u;',
        'if (branch_taken_0x1610f0) {$1            if (GPR_U32(ctx, 5) == 0) { SET_GPR_S32(ctx, 5, (int32_t)GPR_U32(ctx, 7)); }$1            ctx->pc = 0x161120u;'
    $c = $c -replace '// 0x1610fc: 0x8ca50000  lw          \$a1, 0x0\(\$a1\).*?goto label_1610f0;',
        'uint32_t nextBlock = READ32(ADD32(GPR_U32(ctx, 5), 0)); if (nextBlock == 0 || nextBlock == GPR_U32(ctx, 5)) { SET_GPR_S32(ctx, 5, (int32_t)GPR_U32(ctx, 7)); ctx->in_delay_slot = false; ctx->pc = 0x161120u; goto label_161120; } SET_GPR_S32(ctx, 5, (int32_t)nextBlock); ctx->in_delay_slot = false; ctx->pc = 0x1610F0u; if (runtime->eeCheckpointDue()) { return; } goto label_1610f0;'
    $c = $c -replace 'label_161120:(\r?\n)\s+// 0x161120: 0x8ca20004  lw          \$v0, 0x4\(\$a1\)(\r?\n)\s+ctx->pc = 0x161120u;',
        'label_161120:$1    // 0x161120: 0x8ca20004  lw          $v0, 0x4($a1)$1    ctx->pc = 0x161120u;$1    if (GPR_U32(ctx, 5) == 0) { SET_GPR_S32(ctx, 5, (int32_t)GPR_U32(ctx, 7)); }'
    if ($c -notmatch 'ctx->pc = 0x1611D0u; goto label_1611d0;') {
        $c = $c -replace '// 0x1611c8: 0xc05781c  jal         func_15E070',
            "if ((int32_t)(GPR_U32(ctx, 8) - GPR_U32(ctx, 4)) <= 0 || (GPR_U32(ctx, 8) - GPR_U32(ctx, 4)) > 0x01000000u) { ctx->pc = 0x1611D0u; goto label_1611d0; }`n    // 0x1611c8: 0xc05781c  jal         func_15E070"
    }
    Set-Content -LiteralPath $poolFree -Value $c -Encoding UTF8
}

$poolAlloc = Join-Path $runner 'sub_00161210_0x161210.cpp'
if (Test-Path $poolAlloc) {
    $c = Get-Content -LiteralPath $poolAlloc -Raw
    $c = $c -replace 'const bool branch_taken_0x1612ac = \(GPR_U64\(ctx, 16\) == GPR_U64\(ctx, 20\)\);',
        'const bool branch_taken_0x1612ac = (GPR_U64(ctx, 16) == GPR_U64(ctx, 20) || GPR_U64(ctx, 16) == 0);'
    Set-Content -LiteralPath $poolAlloc -Value $c -Encoding UTF8
}

# NFSMW-Port: Patch event queue & observer linked list null pointer loops in sub_00153E48 and sub_00153F28
Copy-Item (Join-Path $gen 'sub_00153E48_0x153e48.cpp') (Join-Path $runner 'sub_00153E48_0x153e48.cpp') -Force
Copy-Item (Join-Path $gen 'sub_00153F28_0x153f28.cpp') (Join-Path $runner 'sub_00153F28_0x153f28.cpp') -Force
Copy-Item (Join-Path $gen 'sub_0015A078_0x15a078.cpp') (Join-Path $runner 'sub_0015A078_0x15a078.cpp') -Force
$evtRemove = Join-Path $runner 'sub_00153E48_0x153e48.cpp'
if (Test-Path $evtRemove) {
    $c = Get-Content -LiteralPath $evtRemove -Raw
    if ($c -notmatch 'sAddr_153e48') {
        $c = $c -replace 'SET_GPR_S32\(ctx, 2, \(int32_t\)READ32\(ADD32\(GPR_U32\(ctx, 4\), 0\)\)\);',
            "SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 0)));`n    if (GPR_U32(ctx, 2) == 0) { ctx->pc = GPR_U32(ctx, 31); SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 0x90)); return; }`n    { uint32_t sAddr_153e48 = GPR_U32(ctx, 2) + 0x34; if (READ32(sAddr_153e48) == 0 || READ32(sAddr_153e48 + 4) == 0) { WRITE32(sAddr_153e48, sAddr_153e48); WRITE32(sAddr_153e48 + 4, sAddr_153e48); } }"
        $c = $c -replace 'label_153e98:(\r?\n)\s+// 0x153e98:',
            "label_153e98:`n    { uint32_t currNode = GPR_U32(ctx, 3); uint32_t sentinel = GPR_U32(ctx, 5); uint32_t nextNode = READ32(ADD32(currNode, 0)); if (nextNode == 0 || nextNode == currNode || nextNode == sentinel) { SET_GPR_S32(ctx, 4, (int32_t)sentinel); ctx->pc = 0x153EB4u; goto label_153eb4; } }`n    // 0x153e98:"
        $c = $c -replace 'const bool branch_taken_0x153e7c = \(GPR_U64\(ctx, 3\) == GPR_U64\(ctx, 6\)\);',
            'const bool branch_taken_0x153e7c = (GPR_U64(ctx, 3) == GPR_U64(ctx, 6) || GPR_U64(ctx, 3) == 0);'
        $c = $c -replace 'const bool branch_taken_0x153e9c = \(GPR_U64\(ctx, 4\) == GPR_U64\(ctx, 5\)\);',
            'const bool branch_taken_0x153e9c = (GPR_U64(ctx, 4) == GPR_U64(ctx, 5) || GPR_U64(ctx, 4) == 0);'
        Set-Content -LiteralPath $evtRemove -Value $c -Encoding UTF8
    }
}

$evtFind = Join-Path $runner 'sub_00153F28_0x153f28.cpp'
if (Test-Path $evtFind) {
    $c = Get-Content -LiteralPath $evtFind -Raw
    if ($c -notmatch 'sAddr_153f28') {
        $c = $c -replace 'SET_GPR_S32\(ctx, 2, \(int32_t\)READ32\(ADD32\(GPR_U32\(ctx, 4\), 0\)\)\);',
            "SET_GPR_S32(ctx, 2, (int32_t)READ32(ADD32(GPR_U32(ctx, 4), 0)));`n    if (GPR_U32(ctx, 2) == 0) { ctx->pc = GPR_U32(ctx, 31); SET_GPR_S32(ctx, 29, (int32_t)ADD32(GPR_U32(ctx, 29), 0x90)); return; }`n    { uint32_t sAddr_153f28 = GPR_U32(ctx, 2) + 0x38; if (READ32(sAddr_153f28) == 0 || READ32(sAddr_153f28 + 4) == 0) { WRITE32(sAddr_153f28, sAddr_153f28); WRITE32(sAddr_153f28 + 4, sAddr_153f28); } }"
        $c = $c -replace 'label_153f78:(\r?\n)\s+// 0x153f78:',
            "label_153f78:`n    { uint32_t currNode = GPR_U32(ctx, 3); uint32_t sentinel = GPR_U32(ctx, 5); uint32_t nextNode = READ32(ADD32(currNode, 0)); if (nextNode == 0 || nextNode == currNode || nextNode == sentinel) { SET_GPR_S32(ctx, 4, (int32_t)sentinel); ctx->pc = 0x153F94u; goto label_153f94; } }`n    // 0x153f78:"
        $c = $c -replace 'const bool branch_taken_0x153f5c = \(GPR_U64\(ctx, 3\) == GPR_U64\(ctx, 6\)\);',
            'const bool branch_taken_0x153f5c = (GPR_U64(ctx, 3) == GPR_U64(ctx, 6) || GPR_U64(ctx, 3) == 0);'
        $c = $c -replace 'const bool branch_taken_0x153f7c = \(GPR_U64\(ctx, 4\) == GPR_U64\(ctx, 5\)\);',
            'const bool branch_taken_0x153f7c = (GPR_U64(ctx, 4) == GPR_U64(ctx, 5) || GPR_U64(ctx, 4) == 0);'
        Set-Content -LiteralPath $evtFind -Value $c -Encoding UTF8
    }
}

# NFSMW-Port: Protect against null event manager or uninitialized object in sub_0015A078
$evtRelease = Join-Path $runner 'sub_0015A078_0x15a078.cpp'
if (Test-Path $evtRelease) {
    $c = Get-Content -LiteralPath $evtRelease -Raw
    if ($c -notmatch 'FAST_READ32\(0x538694u\) == 0') {
        $c = $c -replace 'SET_GPR_S32\(ctx, 4, \(int32_t\)FAST_READ32\(0x538694u\)\);',
            "SET_GPR_S32(ctx, 4, (int32_t)FAST_READ32(0x538694u));`n    if (GPR_U32(ctx, 4) == 0) { WRITE32(ADD32(GPR_U32(ctx, 3), 28), GPR_U32(ctx, 0)); ctx->pc = GPR_U32(ctx, 31); return; }"
        Set-Content -LiteralPath $evtRelease -Value $c -Encoding UTF8
    }
}

# NFSMW-Port: Fast-boot hardware delay bypass in sub_002BAEB8 (Attrib::Vault)
$vaultDelay = Join-Path $runner 'sub_002BAEB8_0x2baeb8.cpp'
Copy-Item (Join-Path $gen 'sub_002BAEB8_0x2baeb8.cpp') $vaultDelay -Force
if (Test-Path $vaultDelay) {
    $c = Get-Content -LiteralPath $vaultDelay -Raw
    $c = $c -replace 'SET_GPR_S32\(ctx, 2, \(int32_t\)READ32\(ADD32\(GPR_U32\(ctx, 16\), 4\)\)\);',
        'SET_GPR_S32(ctx, 2, 0); // NFSMW-Port: Fast-boot hardware delay bypass'
    Set-Content -LiteralPath $vaultDelay -Value $c -Encoding UTF8
}

# NFSMW-Port: Protect against poisoned/dead callbacks in event notification sub_0015A760
Copy-Item (Join-Path $gen 'sub_0015A760_0x15a760.cpp') (Join-Path $runner 'sub_0015A760_0x15a760.cpp') -Force
$evtNotify = Join-Path $runner 'sub_0015A760_0x15a760.cpp'
if (Test-Path $evtNotify) {
    $c = Get-Content -LiteralPath $evtNotify -Raw
    $c = $c -replace 'const uint32_t jumpTarget = GPR_U32\(ctx, 3\);(\r?\n)\s+SET_GPR_U32\(ctx, 31, 0x15A7E4u\);',
        'const uint32_t jumpTarget = GPR_U32(ctx, 3);$1        if (jumpTarget < 0x00100000u || jumpTarget >= 0x02000000u || jumpTarget == 0x22222222u) { ctx->pc = 0x15A7E4u; goto label_15a7e4; }$1        SET_GPR_U32(ctx, 31, 0x15A7E4u);'
    Set-Content -LiteralPath $evtNotify -Value $c -Encoding UTF8
}

Step 'Compiling native PC executable'
Get-Process -Name 'ps2EntryRunner' -ErrorAction SilentlyContinue | Stop-Process -Force
if (-not (Test-Path (Join-Path $bld 'CMakeCache.txt'))) {
    Run $cmake @('-S', $rec, '-B', $bld)
}
Run $cmake @('--build', $bld, '--target', 'ps2EntryRunner')

$exe = Get-ChildItem $bld -Recurse -Filter 'ps2EntryRunner.exe' | Select-Object -First 1
Step "SUCCESS! Executable built: $($exe.FullName)"
