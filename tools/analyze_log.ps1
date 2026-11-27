$log = 'nfs-mw-pc/logs/ejecutar.log'
if (-not (Test-Path $log)) {
    Write-Host "Log not found"
    exit
}

Write-Host "=== Search for BootFlow and Screens in ejecutar.log ==="
Get-Content -Path $log | Where-Object { 
    $_ -match '\[nfsmw-screen\]' -or 
    $_ -match '\[nfsmw-fe\]' -or 
    $_ -match '\[nfsmw-fng\]' -or
    $_ -match 'flowState' -or
    $_ -match 'PushScreen' -or
    $_ -match 'MW_LS_'
} | Select-Object -Last 50

Write-Host "`n=== Search for JALR missing targets or panics ==="
Get-Content -Path $log | Where-Object {
    $_ -match 'missing-target' -or
    $_ -match 'panic' -or
    $_ -match 'CRITICAL' -or
    $_ -match 'FATAL'
} | Select-Object -Last 20
