# Decompress JDLZ from ZZDATA2.BIN at sector 197376
$stream = [System.IO.File]::OpenRead("Need for Speed - Most Wanted - Black Edition (Europe, Australia) (En,Fr,De) PS2\NFS\ZZDATA2.BIN")
$pos = [int64]197376 * 2048L
$stream.Seek($pos, [System.IO.SeekOrigin]::Begin)
$header = New-Object byte[] 16
$stream.Read($header, 0, 16)

$magic = [System.Text.Encoding]::ASCII.GetString($header, 0, 4)
$flags = $header[4]
Write-Host ("GLOBALA.BUN at 0x{0:X8}: Magic='{1}' Flags=0x{2:X2}" -f $pos, $magic, $flags)

# JDLZ header:
# 0..3: "JDLZ"
# 4: 0x02
# 5..7: ?
# 8..11: decompressed length
# 12..15: compressed length
$decompLen = [System.BitConverter]::ToUInt32($header, 8)
$compLen = [System.BitConverter]::ToUInt32($header, 12)
Write-Host ("DecompLen: {0} bytes, CompLen: {1} bytes" -f $decompLen, $compLen)

# Read compressed stream
$compData = New-Object byte[] $compLen
$stream.Seek($pos + 16, [System.IO.SeekOrigin]::Begin)
$stream.Read($compData, 0, $compLen)
$stream.Close()

# Simple JDLZ decompressor in PowerShell / C#
$csharp = @"
using System;
public class Jdlz {
    public static byte[] Decompress(byte[] src, int outLen) {
        byte[] dst = new byte[outLen];
        int inPos = 0;
        int outPos = 0;
        uint control = 0;
        int bits = 0;
        while (inPos < src.Length && outPos < outLen) {
            if (bits == 0) {
                control = (uint)(src[inPos] | (src[inPos+1] << 8) | (src[inPos+2] << 16) | (src[inPos+3] << 24));
                inPos += 4;
                bits = 32;
            }
            if ((control & 0x80000000u) == 0) {
                dst[outPos++] = src[inPos++];
            } else {
                int b1 = src[inPos++];
                int b2 = src[inPos++];
                int len = (b1 >> 4) + 3;
                int offset = ((b1 & 0x0F) << 8) | b2;
                int copyFrom = outPos - offset - 1;
                for (int i = 0; i < len && outPos < outLen; i++) {
                    dst[outPos++] = dst[copyFrom + i];
                }
            }
            control <<= 1;
            bits--;
        }
        return dst;
    }
}
"@
Add-Type -TypeDefinition $csharp
$decompData = [Jdlz]::Decompress($compData, $decompLen)
Write-Host ("Decompressed: {0} bytes" -f $decompData.Length)

# Now scan decompressed data for all FNG chunks (0x00030203 and 0x00030210)
for ($i = 0; $i -le $decompData.Length - 16; $i += 4) {
    $cid = [System.BitConverter]::ToUInt32($decompData, $i)
    $csize = [System.BitConverter]::ToUInt32($decompData, $i + 4)
    if ($cid -eq 0x00030203 -or $cid -eq 0x00030210) {
        $chash = [System.BitConverter]::ToUInt32($decompData, $i + 8)
        $str = ""
        for ($k = 8; $k -lt [Math]::Min(128, $csize + 8); $k++) {
            $b = $decompData[$i + $k]
            if ($b -ge 32 -and $b -le 126) { $str += [char]$b }
            elseif ($str.Length -ge 4) { break }
            else { $str = "" }
        }
        Write-Host ("FNG Chunk at offset 0x{0:X8}: ID=0x{1:X8} Size=0x{2:X8} Hash=0x{3:X8} Str='{4}'" -f $i, $cid, $csize, $chash, $str)
    }
}
