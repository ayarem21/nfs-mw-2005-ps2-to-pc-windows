$elfPath = "Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57"
$bytes = [System.IO.File]::ReadAllBytes($elfPath)

$startVa = 0x004D2000
$offset = $startVa - 0x100000 + 0x1000 # Wait, what is the exact base offset?
# Let's verify file offset of 0x100000
# From previous run: Segment: vaddr=0x100000 filesz=0x4ABEDC fileOff=0x3D3038 for 0x004D2038
# 0x004D2038 - 0x100000 = 0x3D2038
# fileOff was 0x3D3038. Notice: 0x3D3038 - 0x3D2038 = 0x1000!
# So file offset = VA - 0x100000 + 0x1000!

$fileBase = $startVa - 0x100000 + 0x1000
Write-Host ("Memory around 0x{0:X8}:" -f $startVa)
for ($i = 0; $i -lt 32; $i++) {
    $va = $startVa + ($i * 4)
    $fo = $fileBase + ($i * 4)
    $val = [System.BitConverter]::ToUInt32($bytes, $fo)
    Write-Host ("  0x{0:X8} (+{1:X2}): 0x{2:X8}" -f $va, ($i * 4), $val)
}
