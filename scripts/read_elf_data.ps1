$path = (Get-ChildItem -Path . -Recurse -Filter 'SLES_538.57' | Select-Object -First 1).FullName
$fs = [System.IO.File]::OpenRead($path)
$br = New-Object System.IO.BinaryReader($fs)
$fs.Position = 0x004A7E88
$words = New-Object uint32[] 20
for ($i = 0; $i -lt 20; $i++) {
    $words[$i] = $br.ReadUInt32()
    Write-Host ("+0x{0:X2} (word {1,2}): 0x{2:X8}" -f ($i * 4), $i, $words[$i])
}
$fs.Close()
