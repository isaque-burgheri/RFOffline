$ErrorActionPreference = 'Stop'
$serverRoot = Join-Path $PSScriptRoot 'rf2232-v0.8.2'
$gameRoot = Join-Path $PSScriptRoot 'cliente-nativo'
foreach ($relative in @('rf2232-v0.8.2\server\windows\gameserver.exe',
                        'rf2232-v0.8.2\server\windows\webserver.exe',
                        'cliente-nativo\RF_Online.bin','cliente-nativo\R3Engine.ini',
                        'cliente-nativo\rflauncher.exe')) {
    if (-not (Test-Path -LiteralPath (Join-Path $PSScriptRoot $relative))) {
        throw "Falta $relative. Coloque o cliente compativel na pasta e execute Preparar-RF.cmd."
    }
}
New-Item -ItemType Directory -Path (Join-Path $serverRoot 'logs') -Force | Out-Null

function Start-LocalService($name, $arguments) {
    $binaryPath = Join-Path $serverRoot "server\windows\$name.exe"
    $existing = Get-CimInstance Win32_Process -Filter "Name='$name.exe'" |
        Where-Object { $_.ExecutablePath -eq $binaryPath }
    if (-not $existing) {
        $startOptions = @{
            FilePath = $binaryPath
            WorkingDirectory = $serverRoot
            WindowStyle = 'Hidden'
            RedirectStandardOutput = (Join-Path $serverRoot "logs\jogar-$name.stdout.log")
            RedirectStandardError = (Join-Path $serverRoot "logs\jogar-$name.stderr.log")
        }
        if ($arguments) { $startOptions.ArgumentList = $arguments }
        Start-Process @startOptions
    }
}

$nativeBinary = Join-Path $gameRoot 'RF_Online.bin'
$nativeProcess = Get-CimInstance Win32_Process -Filter "Name='RF_Online.bin'" |
    Where-Object { $_.ExecutablePath -eq $nativeBinary }
if ($nativeProcess) {
    Write-Host 'O RF local ja esta aberto. Use a janela RF Online.'
    exit 0
}
Start-LocalService 'gameserver' @()
Start-LocalService 'webserver' @('-http', '127.0.0.1:8080')
$ready = $false
for ($attempt = 0; $attempt -lt 60; $attempt++) {
    try {
        $health = Invoke-WebRequest 'http://127.0.0.1:8080/healthz' -UseBasicParsing -TimeoutSec 2
        $tcp = New-Object Net.Sockets.TcpClient
        try { $tcp.Connect('127.0.0.1', 27800); $ready = $tcp.Connected -and $health.StatusCode -eq 200 } finally { $tcp.Dispose() }
        if ($ready) { break }
    } catch { }
    Start-Sleep -Milliseconds 500
}
if (-not $ready) { throw 'O servidor nao ficou pronto. Consulte os logs na pasta rf2232-v0.8.2\logs.' }

Write-Host 'Servidor pronto. Entre no launcher com sua conta local.'
# Aplica a preferencia antes de abrir: o jogo em execucao pode regravar o INI ao sair.
Add-Type -AssemblyName System.Windows.Forms
$screenBounds = [System.Windows.Forms.Screen]::PrimaryScreen.Bounds
$displayConfig = Join-Path $gameRoot 'R3Engine.ini'
$displayText = [IO.File]::ReadAllText($displayConfig)
$displayText = [regex]::Replace($displayText, '(?m)^bFullScreen=.*$', 'bFullScreen=TRUE')
$displayText = [regex]::Replace($displayText, '(?m)^ScreenXSize=.*$', ('ScreenXSize=' + $screenBounds.Width))
$displayText = [regex]::Replace($displayText, '(?m)^ScreenYSize=.*$', ('ScreenYSize=' + $screenBounds.Height))
[IO.File]::WriteAllText($displayConfig, $displayText)
Start-Process -FilePath (Join-Path $gameRoot 'rflauncher.exe') -WorkingDirectory $gameRoot
