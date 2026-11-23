$logPath = "nfs-mw-pc/logs/ejecutar.log"
Select-String -Path $logPath -Pattern "022D1590|022D1|022d1" | Select-Object -First 30 | ForEach-Object { $_.Line }
