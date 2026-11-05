$elfPath = "e:\recompile\ps2\need for speed most wanted\Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57"
$stream = [System.IO.File]::OpenRead($elfPath)
$reader = New-Object System.IO.BinaryReader($stream)
$reader.BaseStream.Seek(28, [System.IO.SeekOrigin]::Begin) | Out-Null
$phoff = $reader.ReadUInt32()
$reader.BaseStream.Seek(44, [System.IO.SeekOrigin]::Begin) | Out-Null
$phnum = $reader.ReadUInt16()
Write-Host "phoff=$phoff, phnum=$phnum"
for ($i = 0; $i -lt $phnum; $i++) {
    $reader.BaseStream.Seek($phoff + $i * 32, [System.IO.SeekOrigin]::Begin) | Out-Null
    $type = $reader.ReadUInt32()
    $offset = $reader.ReadUInt32()
    $vaddr = $reader.ReadUInt32()
    $paddr = $reader.ReadUInt32()
    $filesz = $reader.ReadUInt32()
    $memsz = $reader.ReadUInt32()
    Write-Host ("Seg {0}: type=0x{1:X8} offset=0x{2:X8} vaddr=0x{3:X8} filesz=0x{4:X8} memsz=0x{5:X8}" -f $i, $type, $offset, $vaddr, $filesz, $memsz)
}

# Check address 0x004C9240 virtual -> file offset = 0x004C9240 - vaddr + offset
$targetVaddr = 0x004C9240
$fileOffset = $targetVaddr - 0x00100000 + 0x00001000
Write-Host "Assuming vaddr=0x100000 and offset=0x1000 -> fileOffset=0x$([Convert]::ToString($fileOffset, 16))"
$reader.BaseStream.Seek($fileOffset, [System.IO.SeekOrigin]::Begin) | Out-Null
for ($i = 0; $i -lt 16; $i++) {
    $val = $reader.ReadUInt32()
    Write-Host ("entry {0,2}: 0x{1:X8}" -f $i, $val)
}
$reader.Close()
$stream.Close()
