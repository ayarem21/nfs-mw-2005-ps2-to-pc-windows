$gameDir = "Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\NFS"
function CalcHash([string]$s) {
    [int64]$h = 0xFFFFFFFFL
    foreach ($ch in $s.ToCharArray()) {
        [char]$c = $ch
        if ($c -ge 'a' -and $c -le 'z') { $c = [char]([int]$c - 32) }
        $h = (($h * 33L) + [int64][int][byte][char]$c) -band 0xFFFFFFFFL
    }
    return [uint32]$h
}

$names = @(
    "MW_LS_Splash.fng",
    "WS_MW_LS_Splash.fng",
    "Loading.fng",
    "WS_Loading.fng",
    "loading_boot.fng",
    "MainMenu.fng",
    "WS_MainMenu.fng"
)

foreach ($n in $names) {
    $h = CalcHash $n
    Write-Host ("Hash('{0}') = 0x{1:X8}" -f $n, $h)
}

Write-Host "Scanning ZDIR.BIN..."
$zdirBytes = [System.IO.File]::ReadAllBytes("$gameDir\ZDIR.BIN")
Write-Host ("ZDIR.BIN size: {0} bytes" -f $zdirBytes.Length)
foreach ($n in $names) {
    $h = CalcHash $n
    $hBytes = [System.BitConverter]::GetBytes($h)
    for ($i = 0; $i -le $zdirBytes.Length - 4; $i += 4) {
        if ($zdirBytes[$i] -eq $hBytes[0] -and $zdirBytes[$i+1] -eq $hBytes[1] -and $zdirBytes[$i+2] -eq $hBytes[2] -and $zdirBytes[$i+3] -eq $hBytes[3]) {
            Write-Host ("Found hash 0x{0:X8} for '{1}' in ZDIR at offset 0x{2:X8}" -f $h, $n, $i)
        }
    }
}
