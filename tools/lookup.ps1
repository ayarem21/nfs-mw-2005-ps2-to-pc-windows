param(
    [string[]]$Addrs
)
$csv = Import-Csv -Path 'nfs-mw-pc/config/funcmap.csv'
foreach ($a in $Addrs) {
    $val = [Convert]::ToUInt32($a, 16)
    $found = $false
    foreach ($row in $csv) {
        $s = [Convert]::ToUInt32($row.Start, 16)
        $e = [Convert]::ToUInt32($row.End, 16)
        if ($val -ge $s -and $val -lt $e) {
            Write-Host ("0x{0:X8} -> {1} [0x{2:X8} - 0x{3:X8}]" -f $val, $row.Name, $s, $e)
            $found = $true
            break
        }
    }
    if (-not $found) {
        Write-Host ("0x{0:X8} -> NOT FOUND in funcmap" -f $val)
    }
}
