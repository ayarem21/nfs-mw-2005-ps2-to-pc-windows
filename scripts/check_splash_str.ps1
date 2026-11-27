$bytes = [System.IO.File]::ReadAllBytes("Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57")
$addrs = @(0x004FE580, 0x004FE5A0)
foreach ($vaddr in $addrs) {
    $fileOff = $vaddr - 0x00100000 + 0x1000
    $str = ""
    for ($i = 0; $i -lt 64; $i++) {
        $b = $bytes[$fileOff + $i]
        if ($b -eq 0) { break }
        $str += [char]$b
    }
    Write-Host ("String at 0x{0:X8}: '{1}'" -f $vaddr, $str)
}
