$elfPath = "Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57"
$stream = [System.IO.File]::OpenRead($elfPath)
$reader = New-Object System.IO.BinaryReader($stream)

function ReadU32($stream, $reader, $vaddr) {
    $offset = $vaddr - 0x00100000 + 0x1000
    $stream.Seek($offset, [System.IO.SeekOrigin]::Begin) | Out-Null
    return $reader.ReadUInt32()
}

$start = 0x0050C000
$end   = 0x0050E000

for ($addr = $start; $addr -lt $end; $addr += 4) {
    $val = ReadU32 $stream $reader $addr
    if ($val -ge 0x00100000 -and $val -le 0x005ABEDC) {
        Write-Host ("0x" + $addr.ToString("X8") + ": 0x" + $val.ToString("X8"))
    }
}

$reader.Close()
$stream.Close()
