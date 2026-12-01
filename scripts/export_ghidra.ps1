param(
    [string]$GhidraPath = $env:GHIDRA_INSTALL_DIR,
    [switch]$Reanalyze
)

$ErrorActionPreference = 'Stop'
$workspace = (Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '..\..')).Path
$port = Join-Path $workspace 'nfsport'
if (-not $GhidraPath) {
    $GhidraPath = Join-Path $port 'ghidra-tools\ghidra_12.2_PUBLIC'
}
$install = (Resolve-Path -LiteralPath $GhidraPath).Path
$prefix = $workspace.TrimEnd('\') + '\'
if (-not $install.StartsWith($prefix, [StringComparison]::OrdinalIgnoreCase)) {
    throw 'Ghidra and its R5900 extension must be installed in this workspace.'
}
if (-not $env:JAVA_HOME) { throw 'Set JAVA_HOME to a 64-bit JDK supported by Ghidra.' }
$java = Join-Path $env:JAVA_HOME 'bin\java.exe'
$utilityJar = Join-Path $install 'Ghidra\Framework\Utility\lib\Utility.jar'
$launchJar = Join-Path $install 'support\LaunchSupport.jar'
$elf = (Resolve-Path -LiteralPath (Join-Path $port 'SLES_538.57')).Path
$elfHash = (Get-FileHash -LiteralPath $elf -Algorithm SHA256).Hash
$language = 'r5900:LE:32:default'

$state = Join-Path $port 'ghidra-analysis'
$projectName = "SLES-53857-$($elfHash.Substring(0, 12).ToLowerInvariant())"
$projects = Join-Path $state 'projects'
$run = Join-Path $state ("runs\" + [Guid]::NewGuid().ToString('N'))
$out = Join-Path $workspace 'tools\recomp_helper\exports'
$profile = Join-Path $state 'profile'
$temp = Join-Path $state 'temp'
$cache = Join-Path $state 'cache'
foreach ($dir in $projects, $run, $profile, $temp, $cache) {
    [IO.Directory]::CreateDirectory($dir) | Out-Null
}
$priorTemp = $env:TEMP
$priorTmp = $env:TMP
try {
    $env:TEMP = $temp
    $env:TMP = $temp
    $isolated = @(
        "-Duser.home=$profile", "-Djava.io.tmpdir=$temp", "-Dapplication.tempdir=$temp",
        "-Dapplication.settingsdir=$profile", "-Dapplication.cachedir=$cache"
    )
    $vm = @(& $java @isolated -cp $launchJar LaunchSupport $install -vmargs)
    if ($LASTEXITCODE -ne 0) { throw "Ghidra LaunchSupport failed ($LASTEXITCODE)." }

    $project = Join-Path $projects "$projectName.gpr"
    if (Test-Path -LiteralPath $project) {
        $operation = @('-process', 'SLES_538.57')
        if (-not $Reanalyze) { $operation += '-noanalysis' }
    } else {
        $operation = @('-import', $elf, '-processor', $language)
    }

    $scriptPath = @(
        (Join-Path $workspace 'PS2Recomp\ps2xRecomp\tools\ghidra'),
        (Join-Path $PSScriptRoot '..\tools\ghidra')
    ) -join ';'
    $toml = Join-Path $run 'SLES-53857.ghidra.toml'
    $csv = Join-Path $run 'SLES-53857.ghidra.csv'
    $json = Join-Path $run 'SLES-53857.ghidra.json'
    $log = Join-Path $run 'application.log'
    Write-Host "Ghidra project: $project"
    Write-Host "Ghidra log: $log"
    $headless = @(
        'ghidra.Ghidra', 'ghidra.app.util.headless.AnalyzeHeadless', $projects, $projectName
    ) + $operation + @(
        '-scriptPath', $scriptPath, '-log', $log, '-scriptlog', (Join-Path $run 'scripts.log'),
        '-postScript', 'ExportPS2Functions.java', $toml, $csv,
        '-postScript', 'ExportRecompMetadata.java', $json
    )
    & $java @vm @isolated -Xmx4G '-Djava.awt.headless=true' -cp $utilityJar @headless
    if ($LASTEXITCODE -ne 0) { throw "Ghidra Headless Analyzer failed ($LASTEXITCODE). See $log." }

    $metadata = Get-Content -Raw -LiteralPath $json | ConvertFrom-Json -AsHashtable
    if ($metadata.sha256 -ne $elfHash -or $metadata.language -ne $language -or
        $metadata.functions.Count -eq 0) {
        throw "Ghidra export did not match the R5900 analysis of $elf. See $log."
    }
    $map = @(Import-Csv -LiteralPath $csv)
    if ($map.Count -eq 0) { throw "Ghidra exported an empty CSV. See $log." }
    [IO.Directory]::CreateDirectory($out) | Out-Null
    $config = (Get-Content -Raw -LiteralPath $toml) -replace '(?m)^ghidra_output\s*=.*$',
        'ghidra_output = "SLES-53857.ghidra.csv"'
    $publishedToml = Join-Path $out (Split-Path -Leaf $toml)
    [IO.File]::WriteAllText($publishedToml, $config, [Text.UTF8Encoding]::new($false))
    Copy-Item -LiteralPath $csv,$json -Destination $out
    Write-Host "Ghidra exported $($metadata.functions.Count) functions and $($map.Count) CSV rows."
    $builder = Join-Path $workspace 'tools\recomp_helper\build_callgraph.py'
    & python -B $builder
    if ($LASTEXITCODE -ne 0) { throw "Callgraph rebuild failed ($LASTEXITCODE)." }
} finally {
    $env:TEMP = $priorTemp
    $env:TMP = $priorTmp
}

