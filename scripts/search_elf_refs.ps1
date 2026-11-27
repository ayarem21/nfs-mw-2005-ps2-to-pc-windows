$elfPath = "Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\SLES_538.57"
$bytes = [System.IO.File]::ReadAllBytes($elfPath)

# 0x004EE8D0:
# If HI/LO: lui $r, 0x004F ; addiu $r, -0x1730 (0xE8D0)
# lui opcode: 0011 1100 000r rrrr 0000 0000 0100 1111 (0x3C00004F | (reg << 16))
# addiu opcode: 0010 0100 rrrr rrrr 1110 1000 1101 0000 (0x2400E8D0)
# Also check direct 32-bit pointer in .data / .rodata: 0x004EE8D0
$ptrBytes = [System.BitConverter]::GetBytes([uint32]0x004EE8D0)
for ($i = 0; $i -le $bytes.Length - 4; $i += 4) {
    if ($bytes[$i] -eq $ptrBytes[0] -and $bytes[$i+1] -eq $ptrBytes[1] -and $bytes[$i+2] -eq $ptrBytes[2] -and $bytes[$i+3] -eq $ptrBytes[3]) {
        $vaddr = $i - 0x1000 + 0x00100000
        Write-Host ("Found 32-bit pointer 0x004EE8D0 at vaddr 0x{0:X8}" -f $vaddr)
    }
}

# Also search lui 0x004F / addiu -0x1730
for ($i = 0; $i -le $bytes.Length - 8; $i += 4) {
    $w1 = [System.BitConverter]::ToUInt32($bytes, $i)
    if (($w1 -band 0xFFFF0000) -eq 0x3C000000) { # lui $r, imm
        $reg = ($w1 -shr 16) -band 0x1F
        $imm = $w1 -band 0xFFFF
        if ($imm -eq 0x004F -or $imm -eq 0x004E) {
            # check next few instructions for addiu $r, $r, imm
            for ($k = 1; $k -le 4; $k++) {
                if ($i + $k*4 + 4 -le $bytes.Length) {
                    $w2 = [System.BitConverter]::ToUInt32($bytes, $i + $k*4)
                    $op = ($w2 -shr 26) -band 0x3F
                    $rs = ($w2 -shr 21) -band 0x1F
                    $rt = ($w2 -shr 16) -band 0x1F
                    $imm2 = [int16]($w2 -band 0xFFFF)
                    $fullAddr = ([int64]$imm -shl 16) + $imm2
                    if ($fullAddr -eq 0x004EE8D0 -or $fullAddr -eq 0x004EE8E0 -or $fullAddr -eq 0x004EE890) {
                        $vaddr = $i - 0x1000 + 0x00100000
                        Write-Host ("Found MIPS ref to 0x{0:X8} at vaddr 0x{1:X8}" -f $fullAddr, $vaddr)
                    }
                }
            }
        }
    }
}
