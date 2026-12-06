# ==============================================================================
# Need for Speed: Most Wanted — Common Paths & PowerShell Helpers
# Dot-sourced via: . (Join-Path $PSScriptRoot 'common.ps1')
# ==============================================================================

$RepoRoot      = Split-Path -Parent $PSScriptRoot
$WorkspaceRoot = Split-Path -Parent $RepoRoot
$LogsDir       = Join-Path $RepoRoot 'logs'
New-Item -ItemType Directory -Force -Path $LogsDir | Out-Null

# PS2Recomp source repository
$LocalPS2Recomp    = Join-Path $WorkspaceRoot 'PS2Recomp'
$PS2RecompUrl      = 'https://github.com/ran-j/PS2Recomp.git'
$PS2RecompCommit   = 'e5636981a1c9de368f6b71e819c3dc188dfedbf4'
$ParallelGSUrl     = 'https://github.com/Themaister/parallel-gs.git'
$ParallelGSCommit  = 'cc6184af7e0c03da603045ca371ffa5dae9b0655'

function Get-NativeGit {
    if (Test-Path -LiteralPath 'D:\IDP\dependencies\Git\cmd\git.exe') {
        return 'D:\IDP\dependencies\Git\cmd\git.exe'
    }
    $cmd = Get-Command git -ErrorAction SilentlyContinue
    if ($cmd) { return $cmd.Source }
    return 'git'
}

# Working directory for build artifacts located strictly inside workspace session folder
function Get-NfsWorkDir {
    if ($env:NFSMW_WORK) { return $env:NFSMW_WORK }
    return Join-Path $WorkspaceRoot 'nfsport'
}

function Get-ParallelGSDir {
    if ($env:NFSMW_PARALLEL_GS_ROOT) { return $env:NFSMW_PARALLEL_GS_ROOT }
    return Join-Path (Get-NfsWorkDir) 'parallel-gs'
}

# Locate SLES_538.57 ELF binary
function Get-NfsElf {
    $candidates = @()
    if ($env:NFSMW_ELF) { $candidates += $env:NFSMW_ELF }
    
    # 1. Extracted game ROM folder in workspace
    $candidates += (Join-Path $WorkspaceRoot 'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57')
    # 2. Local game\ directory inside port
    $candidates += (Join-Path $RepoRoot 'game\SLES_538.57')

    foreach ($c in $candidates) {
        if (Test-Path -LiteralPath $c) { return (Resolve-Path -LiteralPath $c).Path }
    }
    throw "Could not find SLES_538.57. Please verify game ROM folder or define NFSMW_ELF. Searched in:`n  $($candidates -join "`n  ")"
}

# Locate NFS asset directory
function Get-NfsGameDir {
    $candidates = @()
    if ($env:NFSMW_GAME_DIR) { $candidates += $env:NFSMW_GAME_DIR }
    
    $candidates += (Join-Path $WorkspaceRoot 'Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2')
    $candidates += (Join-Path $RepoRoot 'game')

    foreach ($c in $candidates) {
        if (Test-Path -LiteralPath (Join-Path $c 'NFS')) { return (Resolve-Path -LiteralPath $c).Path }
    }
    return $null
}

# Locate Visual Studio vcvars64.bat
function Get-VsVarsPath {
    $candidates = @(
        'E:\recompile\ide\VisualStudio\VC\Auxiliary\Build\vcvars64.bat',
        'E:\recompile\ide\VisualStudio\VC\Auxiliary\Build\vcvarsall.bat',
        'C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat',
        'C:\Program Files\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat'
    )
    foreach ($c in $candidates) {
        if (Test-Path -LiteralPath $c) { return $c }
    }
    return $null
}

# Locate native Windows CMake (avoiding MSYS2 POSIX path conversion)
function Get-NativeCMake {
    $candidates = @(
        'E:\recompile\ide\VisualStudio\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe',
        'C:\Program Files\CMake\bin\cmake.exe'
    )
    foreach ($c in $candidates) {
        if (Test-Path -LiteralPath $c) { return $c }
    }
    return 'cmake'
}

# Locate native Ninja
function Get-NativeNinja {
    $candidates = @(
        'E:\recompile\ide\VisualStudio\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja\ninja.exe',
        'C:\Users\ayare\AppData\Local\Programs\Python\Python314\Scripts\ninja.exe'
    )
    foreach ($c in $candidates) {
        if (Test-Path -LiteralPath $c) { return $c }
    }
    return 'ninja'
}

# Pure PowerShell Visual Studio Environment Loader (no cmd.exe / no COM)
function Enter-VsEnvironment {
    [CmdletBinding()]
    param()

    $buildTmp = Join-Path (Get-NfsWorkDir) 'temp\build-tmp'
    New-Item -ItemType Directory -Force -Path $buildTmp | Out-Null
    $env:TEMP = $buildTmp
    $env:TMP  = $buildTmp

    $cmakeBin = Split-Path -Parent (Get-NativeCMake)
    $ninjaBin = Split-Path -Parent (Get-NativeNinja)
    $prependPaths = @()
    if ($cmakeBin) { $prependPaths += $cmakeBin }
    if ($ninjaBin) { $prependPaths += $ninjaBin }

    if (-not (Get-Command cl -ErrorAction SilentlyContinue)) {
        $vsRoots = @(
            'E:\recompile\ide\VisualStudio',
            'C:\Program Files\Microsoft Visual Studio\2022\Community',
            'C:\Program Files\Microsoft Visual Studio\2022\BuildTools'
        )
        $vcToolsDir = $null
        foreach ($r in $vsRoots) {
            $msvcBase = Join-Path $r 'VC\Tools\MSVC'
            if (Test-Path -LiteralPath $msvcBase) {
                $latest = Get-ChildItem -LiteralPath $msvcBase -Directory | Sort-Object Name -Descending | Select-Object -First 1
                if ($latest) { $vcToolsDir = $latest.FullName; break }
            }
        }
        if (-not $vcToolsDir) {
            throw "Could not find MSVC toolchain under VC\Tools\MSVC."
        }

        $sdkRoots = @(
            'E:\Windows Kits\10',
            'C:\Program Files (x86)\Windows Kits\10'
        )
        $sdkRoot = $null
        $sdkVer  = $null
        foreach ($sr in $sdkRoots) {
            $incBase = Join-Path $sr 'Include'
            if (Test-Path -LiteralPath $incBase) {
                $latestSdk = Get-ChildItem -LiteralPath $incBase -Directory | Where-Object { $_.Name -match '^\d+\.' } | Sort-Object Name -Descending | Select-Object -First 1
                if ($latestSdk) {
                    $sdkRoot = $sr
                    $sdkVer  = $latestSdk.Name
                    break
                }
            }
        }
        if (-not $sdkRoot) {
            throw "Could not find Windows 10/11 SDK."
        }

        $vcBin  = Join-Path $vcToolsDir 'bin\Hostx64\x64'
        $sdkBin = Join-Path $sdkRoot "bin\$sdkVer\x64"
        $prependPaths = @($vcBin, $sdkBin) + $prependPaths

        $incDirs = @(
            (Join-Path $vcToolsDir 'include'),
            (Join-Path $vcToolsDir 'atlmfc\include'),
            (Join-Path $sdkRoot "Include\$sdkVer\ucrt"),
            (Join-Path $sdkRoot "Include\$sdkVer\shared"),
            (Join-Path $sdkRoot "Include\$sdkVer\um"),
            (Join-Path $sdkRoot "Include\$sdkVer\winrt"),
            (Join-Path $sdkRoot "Include\$sdkVer\cppwinrt")
        ) | Where-Object { Test-Path -LiteralPath $_ }

        $libDirs = @(
            (Join-Path $vcToolsDir 'lib\x64'),
            (Join-Path $vcToolsDir 'atlmfc\lib\x64'),
            (Join-Path $sdkRoot "Lib\$sdkVer\ucrt\x64"),
            (Join-Path $sdkRoot "Lib\$sdkVer\um\x64")
        ) | Where-Object { Test-Path -LiteralPath $_ }

        $env:INCLUDE = ($incDirs -join ';') + ($(if ($env:INCLUDE) { ';' + $env:INCLUDE } else { '' }))
        $env:LIB     = ($libDirs -join ';') + ($(if ($env:LIB)     { ';' + $env:LIB     } else { '' }))
    }

    $currentPathParts = $env:PATH -split ';'
    $toAdd = $prependPaths | Where-Object { $_ -and ($currentPathParts -notcontains $_) }
    if ($toAdd) {
        $env:PATH = ($toAdd -join ';') + ';' + $env:PATH
    }
}
