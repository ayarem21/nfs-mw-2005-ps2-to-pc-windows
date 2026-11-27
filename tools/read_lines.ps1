param([int]$start = 2960, [int]$count = 80)
$lines = Get-Content -Path 'nfs-mw-pc/logs/ejecutar.log'
for ($i = $start; $i -lt ($start + $count) -and $i -lt $lines.Count; $i++) {
    Write-Host ("{0}: {1}" -f $i, $lines[$i])
}
