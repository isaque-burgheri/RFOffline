param([string]$Backup)
$ErrorActionPreference='Stop'
$gameRoot=Join-Path $PSScriptRoot 'cliente-nativo'
$gameBinary=Join-Path $gameRoot 'RF_Online.bin'
if(Get-CimInstance Win32_Process -Filter "Name='RF_Online.bin'" | Where-Object ExecutablePath -eq $gameBinary) {
    throw 'Feche o RF antes de restaurar o visual anterior.'
}
if(-not $Backup) {
    $latest=Get-ChildItem -LiteralPath (Join-Path $PSScriptRoot 'backups') -Directory -Filter 'antes-icones-*' |
        Where-Object {Test-Path -LiteralPath (Join-Path $_.FullName 'manifesto.json')} |
        Sort-Object Name -Descending | Select-Object -First 1
    if(-not $latest){throw 'Backup anterior aos icones nao encontrado nesta instalacao.'}
    $Backup=$latest.FullName
}
$manifest=Get-Content -LiteralPath (Join-Path $Backup 'manifesto.json') -Raw | ConvertFrom-Json
foreach($entry in $manifest.files) {
    if($entry.name -notin @('d3d9.dll','gm-catalogo.tsv','gm-painel.ini')){throw 'Arquivo nao permitido no backup do visual.'}
    $source=Join-Path $Backup ('cliente\'+$entry.name)
    if((Get-FileHash -LiteralPath $source).Hash -ne $entry.sha256){throw 'O backup foi alterado; restauracao interrompida.'}
}
foreach($entry in $manifest.files) {
    Copy-Item -LiteralPath (Join-Path $Backup ('cliente\'+$entry.name)) -Destination (Join-Path $gameRoot $entry.name) -Force
}
Write-Host 'Visual anterior restaurado. Contas e personagens preservados. Reabra o RF.'
