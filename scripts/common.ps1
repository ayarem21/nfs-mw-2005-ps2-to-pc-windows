# ==============================================================================
# Need for Speed: Most Wanted — Common Paths & PowerShell Helpers
# Dot-sourced via: . (Join-Path $PSScriptRoot 'common.ps1')
# ==============================================================================

$RepoRoot      = Split-Path -Parent $PSScriptRoot
$WorkspaceRoot = Split-Path -Parent $RepoRoot
$LogsDir       = Join-Path $RepoRoot 'logs'
New-Item -ItemType Directory -Force -Path $LogsDir | Out-Null

# PS2Recomp source repository
$LocalPS2Recomp   = Join-Path $WorkspaceRoot 'PS2Recomp'
$PS2RecompUrl     = 'https://github.com/ran-j/PS2Recomp.git'
$PS2RecompCommit  = 'c5a9d02573410a2085a4b4b831b0b68ba3515440'

# Working directory for build artifacts located strictly inside workspace session folder
function Get-NfsWorkDir {
    if ($env:NFSMW_WORK) { return $env:NFSMW_WORK }
    return Join-Path $WorkspaceRoot 'nfsport'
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

# Pure PowerShell Visual Studio Environment Loader
function Enter-VsEnvironment {
    [CmdletBinding()]
    param()

    $cmakeBin = Split-Path -Parent (Get-NativeCMake)
    $ninjaBin = Split-Path -Parent (Get-NativeNinja)
    if ($cmakeBin -and -not ($env:PATH -split ';' -contains $cmakeBin)) {
        $env:PATH = "$cmakeBin;$ninjaBin;$env:PATH"
    }

    if (Get-Command cl -ErrorAction SilentlyContinue) {
        return
    }

    $vsVars = Get-VsVarsPath
    if (-not $vsVars) {
        throw "Could not find Visual Studio vcvars64.bat! Please verify your Visual Studio installation."
    }

    Write-Host "[PS] Initializing Visual Studio environment from: $vsVars" -ForegroundColor DarkGray
    $psi = New-Object System.Diagnostics.ProcessStartInfo
    $psi.FileName = "cmd.exe"
    $psi.Arguments = "/c `"`"$vsVars`" >nul 2>&1 && set`""
    $psi.RedirectStandardOutput = $true
    $psi.UseShellExecute = $false
    $psi.CreateNoWindow = $true

    $p = [System.Diagnostics.Process]::Start($psi)
    $output = $p.StandardOutput.ReadToEnd()
    $p.WaitForExit()

    foreach ($line in ($output -split "`r?`n")) {
        if ($line -match '^([^=]+)=(.*)$') {
            [System.Environment]::SetEnvironmentVariable($Matches[1], $Matches[2], 'Process')
        }
    }

    # Ensure native CMake and Ninja are at front of PATH
    $env:PATH = "$cmakeBin;$ninjaBin;$env:PATH"
}
