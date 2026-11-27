$elfPath = "Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57"
$bytes = [System.IO.File]::ReadAllBytes($elfPath)
Write-Host ("ELF size: " + $bytes.Length)

$targets = @("FRONTA", "FRONTB", "FRONTEND", "MW_LS_Splash", "WS_MW_LS_Splash", "Splash", "MainMenu")

foreach ($t in $targets) {
    $tBytes = [System.Text.Encoding]::ASCII.GetBytes($t)
    for ($i = 0; $i -le $bytes.Length - $tBytes.Length; $i++) {
        $match = $true
        for ($j = 0; $j -lt $tBytes.Length; $j++) {
            if ($bytes[$i + $j] -ne $tBytes[$j]) { $match = $false; break }
        }
        if ($match) {
            # convert file offset to vaddr: ELF load address is 0x00100000 at file offset 0x1000
            $vaddr = $i - 0x1000 + 0x00100000
            # Read string
            $end = $i
            while ($end -lt $bytes.Length -and $bytes[$end] -ne 0) { $end++ }
            $str = [System.Text.Encoding]::ASCII.GetString($bytes, $i, $end - $i)
            Write-Host ("Found '{0}' at offset 0x{1:X8} (vaddr 0x{2:X8}): '{3}'" -f $t, $i, $vaddr, $str)
        }
    }
}
