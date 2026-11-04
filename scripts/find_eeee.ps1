$cpps = Get-ChildItem -Path "e:\recompile\ps2\need for speed most wanted\nfsport\generado" -Filter "sub_*.cpp"
$results = [System.Collections.Generic.List[string]]::new()
foreach ($file in $cpps) {
    $content = [System.IO.File]::ReadAllText($file.FullName)
    if ($content.IndexOf("0xeeee", [System.StringComparison]::OrdinalIgnoreCase) -ge 0 -or $content.IndexOf("0xee, 0xee", [System.StringComparison]::OrdinalIgnoreCase) -ge 0) {
        $results.Add($file.Name)
    }
}
Write-Host ("Found {0} files with 0xeeee:" -f $results.Count)
foreach ($r in $results) {
    Write-Host $r
}
