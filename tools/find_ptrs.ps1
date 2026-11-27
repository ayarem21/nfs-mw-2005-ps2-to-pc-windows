$elf = [System.IO.File]::ReadAllBytes("Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57")
$target1 = 0x004DFC68
$target2 = 0x004EE260

for ($idx = 0; $idx -le $elf.Length - 4; $idx += 4) {
    $val = [BitConverter]::ToUInt32($elf, $idx)
    if ($val -eq $target1 -or $val -eq $target2) {
        $va = $idx - 0x1000 + 0x100000
        Write-Host ("Pointer to loading_boot found at offset 0x{0:X} (VA 0x{1:08X}) -> points to 0x{2:08X}" -f $idx, $va, $val)
    }
}
