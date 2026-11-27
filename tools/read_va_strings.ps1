$elf = [System.IO.File]::ReadAllBytes("Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57")
$addrs = @(0x004E0EB8)
foreach ($va in $addrs) {
    # In ELF, virtual address 0x100000 has file offset 0x1000
    $off = $va - 0x100000 + 0x1000
    if ($off -ge 0 -and $off -lt $elf.Length) {
        $s = ""
        for ($k = 0; $k -lt 32; $k++) {
            $b = $elf[$off + $k]
            if ($b -eq 0) { break }
            $s += [char]$b
        }
        Write-Host ("0x{0:08X} -> '{1}'" -f $va, $s)
    }
}
