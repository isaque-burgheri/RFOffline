$ErrorActionPreference = 'Stop'
$installRoot = Join-Path $PSScriptRoot 'rf2232-v0.8.2'
$gameBinary = Join-Path $installRoot 'server\windows\gameserver.exe'
$existing = Get-CimInstance Win32_Process -Filter "Name='gameserver.exe'" |
    Where-Object { $_.ExecutablePath -eq $gameBinary }
if ($existing) {
    Write-Host 'O servidor RF local ja esta ligado.'
    Start-Process 'http://127.0.0.1:8080/'
} else {
    Start-Process -FilePath (Join-Path $installRoot 'GoMMO_Manager.exe') -WorkingDirectory $installRoot
    Write-Host 'No GoMMO Manager, pressione Start para iniciar os servicos.'
}
