param([switch]$Desativar)
$ErrorActionPreference = 'Stop'
$gameRoot = Join-Path $PSScriptRoot 'cliente-nativo'
$binary = Join-Path $gameRoot 'RF_Online.bin'
$running = Get-CimInstance Win32_Process -Filter "Name='RF_Online.bin'" | Where-Object ExecutablePath -eq $binary
if ($running) { throw 'Feche o RF antes de ativar ou desativar o painel.' }
$target = Join-Path $gameRoot 'd3d9.dll'
$disabled = Join-Path $gameRoot 'gm-painel.desativado.dll'
$source = Join-Path $PSScriptRoot 'gm-painel\build\d3d9.dll'
$catalog = Join-Path $PSScriptRoot 'gm-painel\catalogo\catalogo_completo.tsv'
if ($Desativar) {
    if (Test-Path -LiteralPath $target) {
        if ((Get-FileHash -LiteralPath $target).Hash -ne (Get-FileHash -LiteralPath $source).Hash) {
            throw 'O arquivo DirectX foi alterado. Nao vou mover um arquivo de outro mod.'
        }
        Move-Item -LiteralPath $target -Destination $disabled -Force
    }
    Write-Host 'Painel desativado. Abra o jogo normalmente.'
} else {
    if (-not (Test-Path -LiteralPath $catalog)) { throw 'Falta o catalogo completo de itens do painel.' }
    if (Test-Path -LiteralPath $target) {
        if ((Get-FileHash -LiteralPath $target).Hash -ne (Get-FileHash -LiteralPath $source).Hash) {
            $backup = Join-Path $PSScriptRoot ('backups\painel-gm-anterior-' + (Get-Date -Format 'yyyyMMdd-HHmmss'))
            New-Item -ItemType Directory -Path $backup | Out-Null
            Copy-Item -LiteralPath $target -Destination $backup
        }
    }
    Copy-Item -LiteralPath $source -Destination $target -Force
    Copy-Item -LiteralPath $catalog -Destination (Join-Path $gameRoot 'gm-catalogo.tsv') -Force
    Write-Host 'Painel ativado. No jogo, pressione Delete.'
}
