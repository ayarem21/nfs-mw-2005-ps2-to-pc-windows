$files = Get-ChildItem -Path "nfsport\generado\*.cpp"
Write-Host ("Searching " + $files.Count + " files...")
foreach ($f in $files) {
    $content = [System.IO.File]::ReadAllText($f.FullName)
    if ($content.Contains("4ee8d0") -or $content.Contains("4EE8D0") -or $content.Contains("4ee8e0") -or $content.Contains("4EE8E0")) {
        Write-Host ("Found reference in " + $f.Name)
    }
}
