param([string]$Destino = (Join-Path $PSScriptRoot 'dist\RFOffline-GitHub'))
$ErrorActionPreference = 'Stop'
$root = [IO.Path]::GetFullPath($PSScriptRoot)
$destination = [IO.Path]::GetFullPath($Destino)
if (Test-Path -LiteralPath $destination) { throw 'O destino ja existe. Escolha uma pasta nova.' }
$files = @('.gitignore','.gitattributes','README.md','Preparar-RF.ps1','Preparar-RF.cmd','Exportar-Projeto.ps1',
    'Preparar-Icones.cmd','Restaurar-Visual-Anterior.ps1','Restaurar-Visual-Anterior.cmd',
    'gm-painel\tools\preparar_icones.py','gm-painel\tools\preparar_miniaturas_monstros.py',
    'Jogar-RF.ps1','Jogar-RF.cmd','Iniciar-RF.ps1','Iniciar-RF.cmd','Abrir-Painel.cmd',
    'Gerenciar-Painel-GM.ps1','Ativar-Painel-GM.cmd','Desativar-Painel-GM.cmd',
    'gm-painel\build.ps1','gm-painel\build\d3d9.dll',
    'gm-painel\tests\dx9_host.cpp','gm-painel\tests\wrapper_compile.cpp',
    'gm-painel\tests\gerar_wrapper.py','gm-painel\tests\device_methods.json',
    'gm-painel\tests\teste_texturas.cpp',
    'gm-painel\catalogo\catalogo_itens.h','gm-painel\catalogo\itens_inativos.h',
    'gm-painel\catalogo\catalogo_completo.tsv','gm-painel\catalogo\extrair_base_completa.py',
    'gm-painel\catalogo\base_completa_resumo.json','gm-painel\catalogo\gerar_recomendacoes.py',
    'gm-painel\catalogo\recomendacoes_accretia.h','gm-painel\catalogo\recomendacoes_verificadas.json',
    'gm-painel\catalogo\gerar_equipamentos_striker.py','gm-painel\catalogo\equipamentos_striker.h',
    'gm-painel\catalogo\equipamentos_striker_verificados.json',
    'gm-painel\catalogo\gerar_equipamentos_accretia.py','gm-painel\catalogo\equipamentos_accretia.h',
    'gm-painel\catalogo\equipamentos_accretia_verificados.json',
    'gm-painel\catalogo\gerar_bellato_cora.py','gm-painel\catalogo\bellato_cora.h',
    'gm-painel\catalogo\bellato_cora_verificados.json','gm-painel\catalogo\gerar_monstros.py',
    'gm-painel\catalogo\monstros_gm.h','gm-painel\catalogo\monstros_verificados.json',
    'tests\Testar-Preparacao.ps1')
foreach ($folder in @('gm-painel\src','gm-painel\vendor\imgui-1.93.1','docs\media')) {
    $files += Get-ChildItem -LiteralPath (Join-Path $root $folder) -File -Recurse |
        ForEach-Object { $_.FullName.Substring($root.Length+1) }
}
foreach ($relative in $files) {
    $source = Join-Path $root $relative
    if (-not (Test-Path -LiteralPath $source -PathType Leaf)) { throw "Arquivo ausente: $relative" }
    $resolvedSource = [IO.Path]::GetFullPath($source)
    if (-not $resolvedSource.StartsWith($root + '\', [StringComparison]::OrdinalIgnoreCase)) {
        throw 'Caminho de origem fora do projeto.'
    }
    $target = Join-Path $destination $relative
    New-Item -ItemType Directory -Path (Split-Path $target) -Force | Out-Null
    Copy-Item -LiteralPath $source -Destination $target
}
Write-Host "Projeto exportado sem contas, progresso, cliente ou servidor: $destination"
