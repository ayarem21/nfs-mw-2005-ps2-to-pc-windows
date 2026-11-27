$bytes = [System.IO.File]::ReadAllBytes("Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57")
$pattern = [System.Text.Encoding]::ASCII.GetBytes("loading_boot")
for ($idx = 0; $idx -le $bytes.Length - $pattern.Length; $idx++) {
    $found = $true
    for ($k = 0; $k -lt $pattern.Length; $k++) {
        if ($bytes[$idx + $k] -ne $pattern[$k]) {
            $found = $false
            break
        }
    }
    if ($found) {
        Write-Host ("Found 'loading_boot' at offset 0x{0:X}" -f $idx)
    }
}
