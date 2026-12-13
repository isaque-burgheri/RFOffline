param([Parameter(Mandatory=$true)][string]$PacoteServidor)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$archive = (Resolve-Path -LiteralPath $PacoteServidor).Path
$fixture = Join-Path ([IO.Path]::GetTempPath()) ('rf-test-' + [guid]::NewGuid().ToString('N').Substring(0,12))
New-Item -ItemType Directory -Path $fixture | Out-Null
foreach ($relative in @('Preparar-RF.ps1','Gerenciar-Painel-GM.ps1','gm-painel\build\d3d9.dll','gm-painel\catalogo\catalogo_completo.tsv')) {
    $target = Join-Path $fixture $relative
    New-Item -ItemType Directory -Path (Split-Path $target) -Force | Out-Null
    Copy-Item -LiteralPath (Join-Path $root $relative) -Destination $target
}
$prepare = Join-Path $fixture 'Preparar-RF.ps1'
function Assert-True($condition, $message) {
    if (-not $condition) { throw "FALHOU: $message" }
    Write-Host "OK: $message"
}

$failed = $false
try { & $prepare -PacoteServidor $archive } catch { $failed = $_.Exception.Message -like '*cliente completo*' }
Assert-True $failed 'recusa instalacao sem cliente'

$client = Join-Path $fixture 'cliente-nativo'
New-Item -ItemType Directory -Path $client | Out-Null
# Deliberately non-executable fixtures: never launch game or server in this test.
'TEST FIXTURE - NOT AN EXECUTABLE' | Set-Content -LiteralPath (Join-Path $client 'RF_Online.bin') -Encoding ASCII
'[Render]' | Set-Content -LiteralPath (Join-Path $client 'R3Engine.ini') -Encoding ASCII
$badArchive = Join-Path $fixture 'arquivo-invalido.zip'
'invalid archive' | Set-Content -LiteralPath $badArchive -Encoding ASCII
$failed = $false
try { & $prepare -PacoteServidor $badArchive } catch { $failed = $_.Exception.Message -like '*SHA-256*' }
Assert-True $failed 'recusa pacote com hash incorreto'
Assert-True (-not (Test-Path -LiteralPath (Join-Path $fixture 'rf2232-v0.8.2'))) 'hash incorreto nao instala servidor'

& $prepare -PacoteServidor $archive
$server = Join-Path $fixture 'rf2232-v0.8.2'
foreach ($relative in @('server\windows\gameserver.exe','server\windows\webserver.exe','GoMMO_Manager.exe')) {
    Assert-True (Test-Path -LiteralPath (Join-Path $server $relative)) "extrai $relative"
}
Assert-True ((Get-FileHash (Join-Path $client 'rflauncher.exe')).Hash -eq
    (Get-FileHash (Join-Path $server 'client\rflauncher.exe')).Hash) 'instala launcher da distribuicao'
Assert-True ((Get-FileHash (Join-Path $client 'd3d9.dll')).Hash -eq
    (Get-FileHash (Join-Path $fixture 'gm-painel\build\d3d9.dll')).Hash) 'instala painel GM correto'
Assert-True ((Get-FileHash (Join-Path $client 'gm-catalogo.tsv')).Hash -eq
    (Get-FileHash (Join-Path $fixture 'gm-painel\catalogo\catalogo_completo.tsv')).Hash) 'instala catalogo completo correto'
$ini = Join-Path $client 'launcher.ini'
$iniText = Get-Content -LiteralPath $ini -Raw
Assert-True ($iniText -match '(?m)^Host=127\.0\.0\.1\r?$' -and
             $iniText -match '(?m)^Password=\r?$' -and
             $iniText -match '(?m)^Remember=false\r?$') 'launcher local e sem senha embutida'

$marker = Join-Path $server 'db\teste-preservacao.txt'
'existing progress fixture' | Set-Content -LiteralPath $marker -Encoding ASCII
Add-Content -LiteralPath $ini -Value '; KEEP EXISTING CONFIG'
$beforeMarker = (Get-FileHash -LiteralPath $marker).Hash
$beforeIni = (Get-FileHash -LiteralPath $ini).Hash
& $prepare -PacoteServidor $badArchive
Assert-True ((Get-FileHash -LiteralPath $marker).Hash -eq $beforeMarker) 'reexecucao preserva dados existentes'
Assert-True ((Get-FileHash -LiteralPath $ini).Hash -eq $beforeIni) 'reexecucao preserva launcher.ini existente'
$checks = @(& $prepare -Verificar)
Assert-True ($checks.Count -eq 6 -and @($checks | Where-Object { -not $_.Presente }).Count -eq 0) 'verificacao identifica todos os arquivos'
Write-Host "PASSOU. Ambiente isolado preservado em $fixture. Nenhum jogo ou servico foi iniciado."
