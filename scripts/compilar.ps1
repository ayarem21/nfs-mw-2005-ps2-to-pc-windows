# ==============================================================================
# Need for Speed: Most Wanted — Повний конвеєр компіляції порту
# Викликається через scripts\2_compilar.cmd або scripts\build.cmd (з vcvars64)
# ==============================================================================
param(
    [switch]$Trazas,
    [switch]$ForceRebuild
)
$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'common.ps1')

# Ensure MSVC environment is loaded in the current PowerShell process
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
$git = 'git'
if (-not (Get-Command git -ErrorAction SilentlyContinue)) { 
    $git = 'c:\devkitPro\msys2\usr\bin\git.exe'
}

function Run([string]$exe, [string[]]$a) {
    Write-Host ">> $exe $($a -join ' ')" -ForegroundColor DarkGray
    & $exe @a
    if ($LASTEXITCODE -ne 0) { throw "Помилка виконання ($LASTEXITCODE): $exe" }
}

function Step([string]$msg) { 
    Write-Host "`n==== [$(Get-Date -Format HH:mm:ss)] $msg ====" -ForegroundColor Cyan 
}

Step 'Перевірка інструментів'
Write-Host "ELF:     $elf"
Write-Host "WorkDir: $work"
Run $git @('--version'); Run $cmake @('--version'); Run $ninja @('--version')

# Підготовка вихідних кодів PS2Recomp у робочій папці
if (-not (Test-Path -LiteralPath (Join-Path $rec 'CMakeLists.txt'))) {
    Step 'Підготовка репозиторію PS2Recomp'
    if (Test-Path -LiteralPath $LocalPS2Recomp) {
        Write-Host "Копіювання PS2Recomp з локальної папки: $LocalPS2Recomp"
        Copy-Item -LiteralPath $LocalPS2Recomp -Destination $rec -Recurse -Force
    } else {
        Write-Host "Клонування PS2Recomp з віддаленого репозиторію: $PS2RecompUrl"
        Run $git @('clone', $PS2RecompUrl, $rec)
    }
}

Push-Location $rec
# Застосування тематичних патчів з nfs-mw-pc/patches (якщо є)
$patchesDir = Join-Path $RepoRoot 'patches'
if (Test-Path $patchesDir) {
    foreach ($patch in (Get-ChildItem -Path $patchesDir -Filter '*.patch')) {
        Write-Host "Застосування патчу: $($patch.Name)"
        Run $git @('apply', '--ignore-whitespace', '--verbose', $patch.FullName)
    }
}
Pop-Location

# Додаємо підтримку заголовків оверрайдів у CMake
$cm = Join-Path $rec 'ps2xRuntime\CMakeLists.txt'
if (Test-Path $cm) {
    if (-not (Select-String -LiteralPath $cm -Pattern 'NFSMW-Port include' -Quiet)) {
        Add-Content -LiteralPath $cm "`n# NFSMW-Port include`ntarget_include_directories(ps2EntryRunner PRIVATE `${CMAKE_CURRENT_SOURCE_DIR}/src/runner)"
    }
}
# NFSMW-Port: /O2 на кожному файлі окремо, без сповільнення лінкера (/GL, /LTCG)
$rm = Join-Path $rec 'ps2xRuntime\cmake\ReleaseMode.cmake'
if (Test-Path -LiteralPath $rm) {
    $t = Get-Content -LiteralPath $rm -Raw
    $t2 = $t -replace '(?m)^\s*/GL\b.*\r?\n', '' `
             -replace '(?m)^\s*/LTCG\b.*\r?\n', '' `
             -replace '/OPT:ICF', '/OPT:NOICF' `
             -replace 'set_property\(TARGET \$\{TargetName\} PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE\)', '# IPO deactivated (NFSMW-Port)'
    if ($t2 -ne $t) { Set-Content -LiteralPath $rm -Value $t2 -NoNewline; Write-Host 'ReleaseMode.cmake: LTCG/GL вимкнено для швидкого паралельного лінкування' -ForegroundColor Green }
}

Step 'Конфігурація CMake'
$cacheFile = Join-Path $bld 'CMakeCache.txt'
if (Test-Path -LiteralPath $cacheFile) {
    $cacheContent = Get-Content -LiteralPath $cacheFile -Raw
    if ($cacheContent -match 'E:/nfsport' -or $cacheContent -match 'E:\\nfsport') {
        Write-Host "Виявлено застарілі шляхи в CMakeCache.txt. Очищення out/build для чистої реконфігурації..." -ForegroundColor Yellow
        Remove-Item -LiteralPath $bld -Recurse -Force
    }
}
$logsEnabled = if ($Trazas) { 'ON' } else { 'OFF' }
Run $cmake @('-S', $rec, '-B', $bld, '-G', 'Ninja', 
              '-DCMAKE_BUILD_TYPE=Release', 
              '-DCMAKE_INTERPROCEDURAL_OPTIMIZATION=OFF',
              "-DPS2X_ENABLE_RUNTIME_LOGS=$logsEnabled",
              '-DPS2X_ENABLE_RUNNER_UNITY_BUILD=ON', 
              '-DPS2X_ENABLE_RUNNER_PCH=ON')

Step 'Збірка рекомпілятора ps2_recomp'
Run $cmake @('--build', $bld, '--target', 'ps2_recomp')

Step 'Генерація C++ коду з SLES_538.57'
if ($ForceRebuild -or -not (Test-Path $gen) -or (Get-ChildItem $gen).Count -eq 0) {
    if (Test-Path $gen) { Remove-Item $gen -Recurse -Force }
    New-Item -ItemType Directory $gen | Out-Null
    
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
    Write-Host "Згенеровано файлів C++: $((Get-ChildItem $gen).Count)" -ForegroundColor Green
} else {
    Write-Host "Згенерований код вже присутній у $gen (використайте -ForceRebuild для перегенерації)." -ForegroundColor Yellow
}

Step 'Копіювання згенерованого коду та оверрайдів у runtime'
$runner = Join-Path $rec 'ps2xRuntime\src\runner'
if (-not (Test-Path $runner)) { New-Item -ItemType Directory -Force -Path $runner | Out-Null }
$existingCount = (Get-ChildItem -LiteralPath $runner -Filter '*.cpp' -File -ErrorAction SilentlyContinue).Count
$genCount = (Get-ChildItem -LiteralPath $gen -Filter '*.cpp' -File -ErrorAction SilentlyContinue).Count
if ($existingCount -ne ($genCount + 1)) {
    Write-Host "Синхронізація згенерованого C++ коду у $runner ($genCount файлів)..."
    Get-ChildItem -LiteralPath $gen -File | Copy-Item -Destination $runner -Force
} else {
    Write-Host "Згенерований код ($genCount файлів) вже синхронізовано у runtime." -ForegroundColor Green
}
Copy-Item -LiteralPath $overrides -Destination (Join-Path $runner 'nfs_overrides.cpp') -Force
Get-ChildItem -LiteralPath (Join-Path $RepoRoot 'src') -Filter '*.h' -File | Copy-Item -Destination $runner -Force

Step 'Компіляція нативного виконуваного файлу ПК-порту'
$unityDir = Join-Path $bld 'ps2xRuntime\CMakeFiles\ps2EntryRunner.dir\Unity'
if (Test-Path -LiteralPath $unityDir) { Get-ChildItem -LiteralPath $unityDir -Filter '*.obj' | Remove-Item -Force }
$runnerObjectDir = Join-Path $bld 'ps2xRuntime\CMakeFiles\ps2EntryRunner.dir'
if (Test-Path -LiteralPath $runnerObjectDir) {
    Get-ChildItem -LiteralPath $runnerObjectDir -Filter '*.pch' -File | Remove-Item -Force
    Get-ChildItem -LiteralPath $runnerObjectDir -Filter 'cmake_pch*.obj' -File | Remove-Item -Force
}

Run $cmake @('-S', $rec, '-B', $bld)
Run $cmake @('--build', $bld, '--target', 'ps2EntryRunner')

$exe = Get-ChildItem $bld -Recurse -Filter 'ps2EntryRunner.exe' | Select-Object -First 1
Step "УСПІХ! Виконуваний файл зібрано: $($exe.FullName)"
