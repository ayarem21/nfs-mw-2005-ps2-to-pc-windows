$bytes = [System.IO.File]::ReadAllBytes("Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57")
$ab = [System.BitConverter]::GetBytes([uint32]0x0025AE90)
for ($i = 0; $i -le $bytes.Length - 4; $i += 4) {
    if ($bytes[$i] -eq $ab[0] -and $bytes[$i+1] -eq $ab[1] -and $bytes[$i+2] -eq $ab[2] -and $bytes[$i+3] -eq $ab[3]) {
        $vaddr = $i - 0x1000 + 0x00100000
        Write-Host ("Found 0x0025AE90 at vaddr 0x{0:X8}" -f $vaddr)
    }
}
