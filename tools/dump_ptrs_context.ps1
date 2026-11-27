$elf = [System.IO.File]::ReadAllBytes("Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57")
$addrs = @(0x0056F7B0, 0x00573DC4)
foreach ($va in $addrs) {
    $off = $va - 0x100000 + 0x1000
    Write-Host ("--- Context at 0x{0:08X} (offset 0x{1:X}) ---" -f $va, $off)
    for ($i = -16; $i -le 32; $i += 4) {
        $curOff = $off + $i
        $curVa = $va + $i
        if ($curOff -ge 0 -and $curOff -le $elf.Length - 4) {
            $w = [BitConverter]::ToUInt32($elf, $curOff)
            Write-Host ("+0x{0:02X} (0x{1:08X}): 0x{2:08X}" -f $i, $curVa, $w)
        }
    }
}
