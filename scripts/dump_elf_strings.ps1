$elfPath = "e:\recompile\ps2\need for speed most wanted\Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57"
$stream = [System.IO.File]::OpenRead($elfPath)
$reader = New-Object System.IO.BinaryReader($stream)

# vaddr 0x004FA460 -> fileOffset = 0x004FA460 - 0x00100000 + 0x1000 = 0x003FB460
$startVaddr = 0x004FA460
$fileOffset = $startVaddr - 0x00100000 + 0x1000
$reader.BaseStream.Seek($fileOffset, [System.IO.SeekOrigin]::Begin) | Out-Null
$data = $reader.ReadBytes(300)

for ($i = 0; $i -lt 300; $i += 16) {
    $hex = ""
    $asc = ""
    for ($j = 0; $j -lt 16; $j++) {
        if ($i + $j -lt 300) {
            $b = $data[$i + $j]
            $hex += ("{0:X2} " -f $b)
            if ($b -ge 32 -and $b -le 126) { $asc += [char]$b } else { $asc += "." }
        }
    }
    Write-Host ("{0:X8}: {1,-48}  {2}" -f ($startVaddr + $i), $hex, $asc)
}

$reader.Close()
$stream.Close()
