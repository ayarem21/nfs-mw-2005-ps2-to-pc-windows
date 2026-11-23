$elfPath = "Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2/SLES_538.57"
$bytes = [System.IO.File]::ReadAllBytes($elfPath)

Write-Host "Exact search for vtable 0x004D2038 assignments..."
# A function setting vtable 0x004D2038 will do:
# lui $rA, 0x004D
# addiu/ori $rA, $rA, 0x2038
# sw $rA, 0($this) (or sd $rA, 0($this))
for ($i = 0; $i -lt ($bytes.Length - 32); $i += 4) {
    $w0 = [System.BitConverter]::ToUInt32($bytes, $i)
    # Check lui $rA, 0x004D: opcode 0x0F (0x3C..004D)
    if (($w0 -shr 26) -eq 0x0F -and ($w0 -band 0xFFFF) -eq 0x004D) {
        $rA = ($w0 -shr 16) -band 0x1F
        for ($step = 1; $step -le 8; $step++) {
            $w1 = [System.BitConverter]::ToUInt32($bytes, $i + ($step * 4))
            $op1 = ($w1 -shr 26) -band 0x3F
            $rs1 = ($w1 -shr 21) -band 0x1F
            $rt1 = ($w1 -shr 16) -band 0x1F
            $imm1 = $w1 -band 0xFFFF
            # addiu: op 0x09, ori: op 0x0D
            if (($op1 -eq 0x09 -or $op1 -eq 0x0D) -and $rs1 -eq $rA -and $imm1 -eq 0x2038) {
                $rVtable = $rt1
                $va = 0x100000 + $i
                Write-Host ("Found vtable 0x004D2038 constructed in reg ${rVtable} at VA=0x{0:X8}" -f $va)
                # Now see where it is stored
                for ($k = $step + 1; $k -le $step + 10; $k++) {
                    $w2 = [System.BitConverter]::ToUInt32($bytes, $i + ($k * 4))
                    $op2 = ($w2 -shr 26) -band 0x3F
                    $base2 = ($w2 -shr 21) -band 0x1F
                    $src2 = ($w2 -shr 16) -band 0x1F
                    $off2 = [System.BitConverter]::ToInt16($bytes, $i + ($k * 4))
                    # sw: op 0x2B, sd: op 0x3F
                    if (($op2 -eq 0x2B -or $op2 -eq 0x3F) -and $src2 -eq $rVtable) {
                        Write-Host ("  Stored by 0x{0:X8}: op=0x{1:X} into offset 0x{2:X}(reg {3})" -f (0x100000 + $i + ($k*4)), $op2, $off2, $base2)
                    }
                }
            }
        }
    }
}
