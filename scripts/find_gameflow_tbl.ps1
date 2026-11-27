$bytes = [System.IO.File]::ReadAllBytes("Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57")
$addrs = @(0x004EE8E0, 0x004EE8A0, 0x004EE8D0, 0x004EE900, 0x004EE920, 0x004EE860)

foreach ($a in $addrs) {
    $ab = [System.BitConverter]::GetBytes([uint32]$a)
    for ($i = 0; $i -le $bytes.Length - 4; $i += 4) {
        if ($bytes[$i] -eq $ab[0] -and $bytes[$i+1] -eq $ab[1] -and $bytes[$i+2] -eq $ab[2] -and $bytes[$i+3] -eq $ab[3]) {
            $vaddr = $i - 0x1000 + 0x00100000
            Write-Host ("Found ptr 0x{0:X8} at vaddr 0x{1:X8}" -f $a, $vaddr)
        }
    }
}
