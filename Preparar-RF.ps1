param([string]$PacoteServidor, [switch]$Verificar)
$ErrorActionPreference = 'Stop'
$serverRoot = Join-Path $PSScriptRoot 'rf2232-v0.8.2'
$clientRoot = Join-Path $PSScriptRoot 'cliente-nativo'
$dll = Join-Path $PSScriptRoot 'gm-painel\build\d3d9.dll'
$expected = '6dbad6663bba63a08ed6e3300cd084e7edc272b9a2246544e7e8721b13ea1af8'
$url = 'https://oldschoolops.com/dl/rf/rf2232-v0.8.2.zip'

if ($Verificar) {
    foreach ($path in @('rf2232-v0.8.2\server\windows\gameserver.exe',
                       'rf2232-v0.8.2\server\windows\webserver.exe',
                       'cliente-nativo\RF_Online.bin', 'cliente-nativo\R3Engine.ini',
                       'cliente-nativo\rflauncher.exe', 'gm-painel\build\d3d9.dll')) {
        [pscustomobject]@{Arquivo=$path; Presente=(Test-Path -LiteralPath (Join-Path $PSScriptRoot $path))}
    }
    return
}
if (-not (Test-Path -LiteralPath (Join-Path $clientRoot 'RF_Online.bin')) -or
    -not (Test-Path -LiteralPath (Join-Path $clientRoot 'R3Engine.ini'))) {
    throw 'Coloque o cliente completo RF 2.2.3.2 compativel em cliente-nativo antes de preparar.'
}
if (-not (Test-Path -LiteralPath $dll)) { throw 'Falta gm-painel\build\d3d9.dll no projeto.' }
$nativeBinary = Join-Path $clientRoot 'RF_Online.bin'
if (Get-CimInstance Win32_Process -Filter "Name='RF_Online.bin'" | Where-Object ExecutablePath -eq $nativeBinary) {
    throw 'Feche o RF antes de preparar ou atualizar esta instalacao.'
}

if (-not (Test-Path -LiteralPath $serverRoot)) {
    $downloadRoot = Join-Path $PSScriptRoot 'downloads'
    New-Item -ItemType Directory -Path $downloadRoot -Force | Out-Null
    if (-not $PacoteServidor) {
        $PacoteServidor = Join-Path $downloadRoot 'rf2232-v0.8.2.zip'
        if (-not (Test-Path -LiteralPath $PacoteServidor)) {
            Write-Host 'Baixando GoMMO 0.8.2 da distribuicao oficial...'
            $partial = $PacoteServidor + '.partial'
            Invoke-WebRequest -Uri $url -OutFile $partial -UseBasicParsing
            if ((Get-FileHash -LiteralPath $partial -Algorithm SHA256).Hash -ne $expected) {
                throw 'Download com SHA-256 diferente. Arquivo .partial preservado; nada foi instalado.'
            }
            Move-Item -LiteralPath $partial -Destination $PacoteServidor
        }
    }
    if ((Get-FileHash -LiteralPath $PacoteServidor -Algorithm SHA256).Hash -ne $expected) {
        throw 'O SHA-256 do pacote difere da versao fixada. Nada foi instalado.'
    }
    # Keep extraction paths short for Windows PowerShell 5.1 / legacy ZIP APIs.
    $tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath())
    $staging = Join-Path $tempRoot ('rf-' + [guid]::NewGuid().ToString('N').Substring(0,12))
    Expand-Archive -LiteralPath $PacoteServidor -DestinationPath $staging
    $candidates = @($staging) + @(Get-ChildItem -LiteralPath $staging -Directory | ForEach-Object FullName)
    $release = @($candidates | Where-Object {
        (Test-Path -LiteralPath (Join-Path $_ 'server\windows\gameserver.exe')) -and
        (Test-Path -LiteralPath (Join-Path $_ 'server\windows\webserver.exe')) -and
        (Test-Path -LiteralPath (Join-Path $_ 'client\rflauncher.exe'))
    })
    if ($release.Count -ne 1) { throw 'Estrutura inesperada no pacote. Extracao preservada para inspecao.' }
    Copy-Item -LiteralPath $release[0] -Destination $serverRoot -Recurse
    $resolvedStaging = [IO.Path]::GetFullPath($staging)
    $safeTempRoot = $tempRoot.TrimEnd('\') + '\'
    if ($resolvedStaging.StartsWith($safeTempRoot, [StringComparison]::OrdinalIgnoreCase) -and
        (Split-Path $resolvedStaging -Leaf) -match '^rf-[0-9a-f]{12}$') {
        Remove-Item -LiteralPath $resolvedStaging -Recurse -Force
    }
    Write-Host 'Servidor instalado. Na primeira vez, use Iniciar-RF.cmd e siga o GoMMO Manager para configurar o administrador.'
} else {
    Write-Host 'Servidor existente preservado, incluindo configuracoes e progresso.'
}

$launcher = Join-Path $clientRoot 'rflauncher.exe'
if (-not (Test-Path -LiteralPath $launcher)) {
    Copy-Item -LiteralPath (Join-Path $serverRoot 'client\rflauncher.exe') -Destination $launcher
}
$ini = Join-Path $clientRoot 'launcher.ini'
if (-not (Test-Path -LiteralPath $ini)) {
    @'
[Game]
Version=2232
[Server]
Host=127.0.0.1
GamePort=27800
AuthPort=27801
[Client]
ClientDir=
ClientBinary=RF_Online.bin
[Credentials]
Remember=false
Email=
Password=
[National]
NationCode=-1
[Update]
URL=
'@ | Set-Content -LiteralPath $ini -Encoding ASCII
}
New-Item -ItemType Directory -Path (Join-Path $serverRoot 'logs') -Force | Out-Null
& (Join-Path $PSScriptRoot 'Gerenciar-Painel-GM.ps1')
$iconTool=Join-Path $PSScriptRoot 'gm-painel\tools\preparar_icones.py'
if((Test-Path -LiteralPath $iconTool) -and (Get-Command python -ErrorAction SilentlyContinue)) {
    & python $iconTool '--client' $clientRoot '--server' $serverRoot
    if($LASTEXITCODE -ne 0){Write-Warning 'Imagens nao preparadas. O painel funciona com simbolos; tente Preparar-Icones.cmd depois.'}
} else {
    Write-Host 'Icones reais sao opcionais: instale Python 3.9+ e use Preparar-Icones.cmd. Sem isso, o painel usa simbolos.'
}
Write-Host 'Preparacao concluida. Depois da configuracao inicial, use Jogar-RF.cmd. Delete abre o painel GM.'
