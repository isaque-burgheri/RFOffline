param([switch]$TestarTexturas)
$ErrorActionPreference = 'Stop'
$compiler = Join-Path $PSScriptRoot 'vendor\llvm-mingw-20261202-msvcrt-x86_64\bin\i686-w64-mingw32-clang++.exe'
$imgui = Join-Path $PSScriptRoot 'vendor\imgui-1.93.1'
$outDir = Join-Path $PSScriptRoot 'build'
New-Item -ItemType Directory -Path $outDir -Force | Out-Null
$sources = @((Join-Path $PSScriptRoot 'src\painel.cpp'), (Join-Path $PSScriptRoot 'src\d3d9.def'))
foreach ($name in @('imgui.cpp','imgui_draw.cpp','imgui_tables.cpp','imgui_widgets.cpp','backends\imgui_impl_win32.cpp','backends\imgui_impl_dx9.cpp')) {
    $sources += Join-Path $imgui $name
}
& $compiler '-std=c++17' '-O2' '-shared' '-static' '-finput-charset=UTF-8' '-I' $imgui @sources '-o' (Join-Path $outDir 'd3d9.dll') '-ldinput8' '-ldxguid' '-ldwmapi' '-luser32' '-lgdi32' '-limm32' '-lole32' '-lwindowscodecs' '-luuid'
if ($LASTEXITCODE -ne 0) { throw 'Falha ao compilar painel.' }
& $compiler '-std=c++17' '-O2' '-static' '-municode' '-mwindows' (Join-Path $PSScriptRoot 'tests\dx9_host.cpp') '-o' (Join-Path $outDir 'Painel-Teste.exe') '-ld3d9' '-ldinput8' '-ldxguid' '-luser32' '-lgdi32'
if ($LASTEXITCODE -ne 0) { throw 'Falha ao compilar teste DirectX.' }
Get-FileHash -LiteralPath (Join-Path $outDir 'd3d9.dll') -Algorithm SHA256
if($TestarTexturas) {
    $testSources=@((Join-Path $PSScriptRoot 'tests\teste_texturas.cpp'))+$sources[2..($sources.Count-1)]
    & $compiler '-std=c++17' '-O2' '-static' '-finput-charset=UTF-8' '-I' $imgui @testSources '-o' (Join-Path $outDir 'Teste-Texturas.exe') '-ldinput8' '-ldxguid' '-ldwmapi' '-luser32' '-lgdi32' '-limm32' '-lole32' '-lwindowscodecs' '-luuid'
    if($LASTEXITCODE -ne 0){throw 'Falha ao compilar teste de texturas.'}
    Push-Location $outDir
    try { & '.\Teste-Texturas.exe'; if($LASTEXITCODE -ne 0){throw 'Teste de texturas falhou.'} }
    finally {Pop-Location}
}
