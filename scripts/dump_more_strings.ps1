$elfPath = "e:\recompile\ps2\need for speed most wanted\Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57"
$stream = [System.IO.File]::OpenRead($elfPath)
$reader = New-Object System.IO.BinaryReader($stream)

$addrs = @(0x004CE9E0)
foreach ($startVaddr in $addrs) {
    $fileOffset = $startVaddr - 0x00100000 + 0x1000
    $reader.BaseStream.Seek($fileOffset, [System.IO.SeekOrigin]::Begin) | Out-Null
    $data = $reader.ReadBytes(64)
    $hex = ""
    $asc = ""
    for ($j = 0; $j -lt 64; $j++) {
        $b = $data[$j]
        $hex += ("{0:X2} " -f $b)
        if ($b -ge 32 -and $b -le 126) { $asc += [char]$b } else { $asc += "." }
    }
    Write-Host ("{0:X8}: {1}  {2}" -f $startVaddr, $hex, $asc)
}

$reader.Close()
$stream.Close()
