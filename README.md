# RF Offline + Painel GM

Projeto para jogar **RF Online 2.2.3.2 Golden Age** localmente no Windows usando
**GoMMO 0.8.2 com SQLite**, com um painel de administração dentro do jogo.
Não é necessário instalar SQL Server ou MySQL.

O repositório guarda os scripts de preparação/inicialização, o código do mod e
uma DLL pronta para uso. O cliente do jogo e o pacote do emulador são externos.
**O RF Online e o GoMMO pertencem aos respectivos autores.**

<p align="center">
  <strong>SEU SERVIDOR LOCAL · SEU ARSENAL GM</strong><br>
  Windows · DirectX 9 · 57.006 itens catalogados · Accretia / Bellato / Cora
</p>

![Prévia animada das abas do Painel GM](docs/media/painel-gm.gif)

<p align="center">
  <strong>Delete</strong> abre o painel · Busca com ícones · Builds por classe · Upgrades · Monstros
</p>

### Por dentro do painel

| Catálogo de itens | Equipamentos por classe |
| :---: | :---: |
| [![Busca e ícones dos itens](docs/media/itens.png)](docs/media/itens.png) | [![Build Striker com peças de armadura](docs/media/builds.png)](docs/media/builds.png) |
| **Upgrades e pacotes** | **Monstros e testes de combate** |
| [![Categoria de upgrades](docs/media/upgrades.png)](docs/media/upgrades.png) | [![Catálogo de monstros](docs/media/monstros.png)](docs/media/monstros.png) |

Clique nas imagens para ampliar. A animação percorre cinco abas do painel real,
renderizado em um teste isolado DirectX 9, sem abrir o RF ou enviar comandos.
As imagens mostram a interface e os ícones locais; não são uma gravação de gameplay.

## O que está incluído

- Inicialização do servidor, portal local e launcher pelo mesmo atalho.
- Preparação com download do servidor oficial e conferência SHA-256.
- Tela cheia na resolução do monitor principal ao iniciar pelo atalho.
- Painel GM desenhado no DirectX 9 do próprio cliente, inclusive em tela cheia.
- Busca de itens por nome/código, filtro de raça e quantidade de 1 a 99.
- Catálogo extraído da base local: **57.006 códigos únicos**, com **50.457 ativos**.
- Filtros de categoria, raça e ativação, com busca por nome português, inglês ou código.
- Aba **Upgrades**: 14 talics, 16 gemas, 7 pacotes que contêm gemas nas saídas
  cadastradas e o aprimorador. A quantidade é ajustável.
- Aba **Builds**: oito classes de Accretia e sete combinações de joias.
  Também inclui 11 perfis Bellato e 10 Cora, com armaduras, armas e joias locais.
- Aba **Monstros**: 1.302 códigos únicos, favoritos para testes, filtros de bosses
  e monstros comuns, com confirmação antes de invocar.
- Atalhos para cura, imortalidade, golpe mortal, upgrades, nível, dinheiro e QG.
- Confirmação para ações que alteram nível, saldo, missão ou localização.
- **Delete** para abrir/fechar; a janela permanece visível após os comandos.
- Visual ampliado, contraste reforçado e ícones reais nos itens, upgrades e builds.
- Miniaturas de Dagnu, Dagan, Dagon e Blink renderizadas dos modelos locais;
  os demais monstros usam símbolos de categoria claramente identificados.

O catálogo representa os códigos encontrados nas tabelas de itens desta base,
não todas as versões de RF. Há 27 códigos duplicados/ambíguos: permanecem
visíveis ao desmarcar “Somente ativos”, com criação bloqueada, assim como os inativos.
Outros 482 códigos vêm de tabelas sem declaração de ativação (Animus, eventos,
torres e itens temporários): estão incluídos para consulta, identificados e
com criação bloqueada nesta interface até que sejam validados.
Ativação na base não garante que todos os efeitos/sistemas sejam implementados pelo emulador.
O servidor verifica a permissão da conta a cada comando: instalar a DLL não
transforma uma conta comum em GM.

## Requisitos

- Windows de 64 bits, PowerShell 5.1 ou superior e conexão para o preparo inicial.
- Cliente completo e compatível com **RF Online 2.2.3.2 Golden Age**.
- Dependências gráficas/áudio legadas exigidas pelo seu cliente, incluindo DirectX 9.
- Espaço para o cliente, servidor extraído e pacote de download, além do repositório.

Prefira uma pasta curta, como `D:\Jogos\RFOffline`: o cliente antigo e ferramentas
do Windows podem ter limitações com caminhos muito longos. A preparação extrai
o ZIP numa pasta temporária curta e depois copia o servidor para o projeto.

O cliente clássico é de 32 bits; o servidor desta distribuição é de 64 bits.
O Imortalv3 AOP sozinho não corresponde ao cliente clássico validado aqui.
Ter o mesmo nome de jogo não garante que um cliente seja compatível.

## Instalação do zero

```powershell
git clone https://github.com/isaque-burgheri/RFOffline.git
cd RFOffline
```

1. Copie **todos os arquivos do cliente compatível** para `cliente-nativo/`.
   `RF_Online.bin` e `R3Engine.ini` devem ficar diretamente nessa pasta,
   e não dentro de outra subpasta. Preserve todas as pastas de dados do jogo.
2. Feche qualquer instância desta cópia do RF e abra **Preparar-RF.cmd**.
   O script baixa o pacote oficial GoMMO 0.8.2 se necessário, verifica seu hash,
   extrai o servidor, adiciona o launcher quando ausente e instala a DLL do painel.
3. Na primeira instalação, abra **Iniciar-RF.cmd**. No GoMMO Manager, inicie os
   serviços e siga o procedimento mostrado para reivindicar o administrador.
   As instruções do próprio Manager têm prioridade sobre capturas/guias de outras versões.
4. Cadastre sua conta local em [Criar conta](http://127.0.0.1:8080/account/).
   Para usar os comandos, conceda a essa conta o nível GM adequado no painel
   administrativo, conforme a [documentação GM do GoMMO](https://oldschoolops.com/docs/gm-accounts/).
5. Abra **Jogar-RF.cmd**, entre no launcher com a conta **local** e jogue.
   Após reiniciar o computador, use esse mesmo atalho: ele inicia os serviços necessários.

Na primeira vez, o servidor cria/usa seus dados locais; uma clonagem não traz
contas, senhas ou personagens de outra instalação. Não existe senha GM fixa neste projeto.
O preparo não altera o antivírus, não abre portas no roteador e não concede GM automaticamente.

Com Python 3.9+ disponível, o preparo também gera o pacote local de ícones usando
o `rfassets.exe` da distribuição. Sem Python ou se a extração falhar, o painel
continua funcionando com símbolos de categoria; use `Preparar-Icones.cmd` depois.
O preparo das imagens pode levar alguns minutos na primeira execução.

### Usar um pacote do servidor já baixado

```powershell
.\Preparar-RF.ps1 -PacoteServidor 'C:\Downloads\rf2232-v0.8.2.zip'
```

A versão é fixada para evitar incompatibilidades. O pacote aceito tem SHA-256:

```text
6dbad6663bba63a08ed6e3300cd084e7edc272b9a2246544e7e8721b13ea1af8
```

Fonte: [distribuição oficial Golden Age](https://oldschoolops.com/games/rf/2232/).
O servidor não é redistribuído neste Git. Sua disponibilidade depende do fornecedor.
Depois de preparado, o jogo usa os serviços locais; não precisa baixar o servidor a cada partida.

### Conferir os arquivos sem instalar

```powershell
.\Preparar-RF.ps1 -Verificar
```

Esse comando apenas lista os arquivos necessários e informa se estão presentes.
Presença dos arquivos não comprova compatibilidade do cliente.

## Como usar o mod de itens e comandos

1. Entre com uma conta GM e carregue o personagem no mapa.
2. Feche o chat do RF e pressione **Delete**.
3. Na aba **Itens**, pesquise por parte do nome ou pelo código, escolha o item,
   ajuste a quantidade e use o botão para criá-lo na mochila.
4. Aguarde o envio terminar e confira a resposta no chat/inventário.

O mod envia o comando `%* CODIGO QUANTIDADE` pelo chat do próprio jogo.
A janela continua visível; os botões ficam bloqueados por aproximadamente um
segundo durante a sequência de envio. Não digite nem movimente o personagem
nesse intervalo. Ao perder o foco do RF, o envio é cancelado e o painel fecha.

A aba **Atalhos** reúne ações frequentes. A aba **Comandos** permite consultar
referências e preencher comandos com argumentos. Alguns comandos alternam
ligado/desligado; confira o retorno do servidor para saber o estado atual.
Alterações de nível/dinheiro não devem ser usadas como simples consulta.

O catálogo completo está em `gm-painel/catalogo/catalogo_completo.tsv`; o
instalador o copia para `cliente-nativo/gm-catalogo.tsv`. Não é preciso acessar
bancos durante o jogo. Se o arquivo faltar, a aba Itens avisa e usa a seleção
antiga de 271 referências como alternativa.

Para atualizar o catálogo a partir de `gamedata_rf2232.db`, com Python 3.9+:

```powershell
python .\gm-painel\catalogo\extrair_base_completa.py
```

O extrator usa somente leitura e não abre bancos de contas/personagens.
O resumo das tabelas, contagens e ambiguidades fica em `base_completa_resumo.json`.
Depois, feche o RF e execute `Ativar-Painel-GM.cmd` para copiar o novo arquivo.
A busca filtra somente quando os campos mudam e desenha as linhas visíveis,
para permitir navegar pela base inteira sem desenhar dezenas de milhares de linhas.

### Upgrades

Escolha Talics, Gemas avulsas, Pacotes de gemas ou Aprimorador no filtro Grupo.
Selecione o item, ajuste a quantidade e clique em “Criar item na mochila”.
Os pacotes foram identificados pelas saídas de `boxitemout`: eles podem sortear
gemas, e não garantem um conjunto completo. O detalhe do pacote mostra os códigos
de gemas encontrados. O botão de upgrade garantido envia `%godhand` e alterna o modo GM.

### Builds de Accretia

Dentro de Builds, selecione **Accretia → Striker → Equipamentos** para testar
armaduras, armas e acessórios de combate. A subaba **Joias** preserva as
combinações anteriores. **As três raças possuem equipamentos e joias por classe**.

O catálogo de recomendações reúne **103 entradas únicas**, sendo **101 ativas**
e duas torres apenas para consulta. São **12 sets completos** nas três linhas:

| Classes | Linha de armadura | Opções de armas e extras |
| --- | --- | --- |
| Striker | Launcher | Cerberus, Leon, lança-chamas, Siege Kits e munição |
| Dementer | Ranger | Gatling Intense, Leon Gatling C e M-72 Relic, com munição compatível |
| Phantom Shadow | Ranger | Opções de tiro e sabre de uma mão; o sabre não é faca de arremesso |
| Punisher | Warrior | Espada e machado Intense, Man Eater e Armor Killer Relic |
| Assaulter | Warrior | Lança e martelo Intense, Vengeance Relic e Leon Lança C |
| Mercenary | Warrior | Armas de uma mão e escudos Accretia Intense/Superior C |
| Scientist | Warrior | Sabres, lançador de granadas, granadas de suporte e escudos |
| Battle Leader | Warrior | Sabre, lançador de granadas, granadas e escudos |

As quatro variantes de cada linha são Ancient/Didalos Tactical 50, Archon/Empire
Executor 50, Intense B e Strength Intense C 55. **Warrior B usa o set 50**: quatro
peças do B 55 estavam inativas na base consultada. Ranger e Launcher B usam 55.
Não se alterou nenhuma ativação para liberar equipamentos.

Os códigos da tabela externa não foram presumidos corretos. Escudos locais:
`idaab55` e `idata56` (ambos exigem 55). Lançador de granadas: `iwgeb55`, com munição O.
Os cartuchos e granadas foram conferidos contra os tipos das armas. Escudos
exigem arma de uma mão; não podem ser equipados simultaneamente com o lançador
de granadas ou com armas de duas mãos. Requisitos de PT/classe continuam valendo.

Torres `gtaa005` e `gtaa007` foram localizadas nos níveis 50/55. Como sua tabela
não declara ativação e a montagem não foi validada, aparecem identificadas
apenas para consulta, sem botão de criação habilitado. Não se inventaram materiais de montagem.

Para reconferir os equipamentos de todas as classes e gerar o cabeçalho usado pelo mod:

```powershell
python .\gm-painel\catalogo\gerar_equipamentos_striker.py
python .\gm-painel\catalogo\gerar_equipamentos_accretia.py
.\gm-painel\build.ps1
```

O gerador valida os 12 sets por raça, nível, ativação e linha de perícia nos
campos da base, além da compatibilidade de munições e das armas de uma mão.
As classes são sugestões de uso, sem alterar as permissões do equipamento.

#### Equipamentos preservados de Striker

O painel inclui **36 entradas verificadas** para Striker:

- Quatro armaduras Launcher completas, com cinco peças cada: Ancient/Didalos
  Tactical 50, Archon/Empire Executor 50, Intense B 55 e Strength Intense C 55.
- Cerberus High 45, Cerberus selado 50, Leon C 55 e Intense Dark Flame 55.
- Seis Siege Kits de nível 50/55, separados entre Launcher e Flame.
- Quatro munições, com quantidade ajustável, e duas opções de capa/jetpack.

Os botões geram peças individuais na mochila. Não equipam, não substituem
equipamentos existentes e não aplicam +7. Nomes e códigos da tabela enviada
foram corrigidos pela base instalada: `iwlub55` é Intense Dark Flame Launcher,
não Cerberus; o Cerberus ativo High é `iwlud04`, nível 45. O kit `sklu005` é
nível 55, e o jetpack Accretia 50 é `ikaa006`; `ikbb006` pertence a Bellato.
Palmas/Archon 55 com os nomes/códigos fornecidos não foram confirmados como tais.
Não se promete que uma opção seja superior às outras nem se calculam bônus de set.

Cada item mostra seu nível e código; passe o mouse no nome para ver a descrição
local e observações. Foguetes IK atendem o Cerberus I e o Leon C K; o lança-chamas
Intense usa combustível J. Use a aba Upgrades para materiais e `%godhand`.

Para reconferir e gerar o cabeçalho dos equipamentos, sem acessar personagens:

```powershell
python .\gm-painel\catalogo\gerar_equipamentos_striker.py
python .\gm-painel\catalogo\gerar_equipamentos_accretia.py
.\gm-painel\build.ps1
```

#### Joias

Selecione a classe e a combinação. Cada classe abre uma sugestão inicial, e
você pode comparar as sete opções. Os botões geram dois amuletos ou dois anéis,
separadamente; não equipam nem substituem seus itens atuais.

Os códigos, nomes, raça, ativação e efeitos individuais de 12 acessórios foram
conferidos na base local. Vários códigos da tabela enviada estavam incorretos:
Flame Predator é `iaahd05`, Infinite Memory é `iiahg05`, Stormknife é `iaaht05`,
Vampiric Butcher é `iaahb05`, BlackBlood Brother é `iadgn02`, Dagnu é `iidgn01`
e Dagan é `iidgn02`. O bracelete 30/30 usa a alternativa local Winner's BraceletB
(`iiaev01`); não se promete o bônus de velocidade indicado na tabela externa.

Os totais sugeridos pelo usuário aparecem identificados como referência,
**não como bônus calculados/confirmados neste servidor**. Isso evita atribuir
ao conjunto números que podem depender de regras diferentes. As sugestões de
classe são orientações manuais, não um cálculo automático de melhor equipamento.
Referências consultadas: [Accessory Builds](https://sites.google.com/view/rfknowledgebase/faq/accessory-builds)
e [HDH](https://rfdatabase.net/accessories/elemental-hora-dark-hall-hdh).

Para reconferir os acessórios e gerar o cabeçalho das recomendações:

```powershell
python .\gm-painel\catalogo\gerar_recomendacoes.py
.\gm-painel\build.ps1
```

### Bellato e Cora

Em **Builds**, selecione a raça, a classe e a subaba **Equipamentos** ou **Joias**.
Bellato inclui Berserker, Armsman, Shield Miller, Hidden Soldier, Sentinel,
Infiltrator, Wizard, Astraler, Holy Chandra, Armor Rider e Metal Smith.
Cora inclui Templar, Guardian, Black Knight, Adventurer, Stealer, Assassin,
Warlock, Dark Priest, Grazier e Artist. Os nomes servem para consulta manual;
o mod não muda a classe do personagem.

Foram verificadas **166 entradas de equipamento** para essas duas raças,
incluindo **24 sets completos de cinco peças** e **16 joias HDH**. Cada classe
filtra as quatro variantes da linha Warrior, Ranger ou Force correspondente.
Nomes locais dos Ancient: Palmas em Bellato e KnightWalker em Cora.
Archon está identificado como nível 50; Strength Intense C 55 não é Archon.
Os códigos da tabela externa foram confrontados com nomes, raça, PT e ativação
dos itens. Não se geraram códigos somente trocando a letra da raça.

As joias têm seis opções: ataque/defesa, precisão, esquiva, híbrida,
alternativa de tanque HDH e vampirismo. Os efeitos individuais são locais;
totais de conjunto não são calculados. Para o bracelete 30/30 não confirmado,
o painel identifica explicitamente que usa uma alternativa HDH e não atribui
a ela os bônus do bracelete da tabela externa.

Arcos usam a munição CD verificada e Gatlings usam FG, compatíveis com C/G
das armas selecionadas. Escudos só combinam com armas de uma mão.
Os equipamentos de Armor Rider afetam o piloto fora do MAU; os botões não
registram robôs nem concedem Animus ao Grazier. Esses sistemas dependem de
seus próprios requisitos e não foram prometidos como implementados pelo mod.

Para reconferir a base local e gerar o cabeçalho:

```powershell
python .\gm-painel\catalogo\gerar_bellato_cora.py
.\gm-painel\build.ps1
```

### Monstros e Pit Bosses para testes

A aba **Monstros** lê o catálogo gerado de `monstercharacter` e suas traduções:
**1.302 códigos únicos**, dos quais **262 têm grau Boss**. Busca por nome em
português/inglês ou código, com filtros e favoritos para os alvos da lista enviada.
Mostra o nível e HP base; presença na tabela não prova funcionamento da IA ou drops.

Selecione um alvo, ajuste a quantidade e clique em **Invocar selecionado**.
O painel mostra uma confirmação com o comando antes de enviar
`%moncall CODIGO QUANTIDADE`. O comando foi conferido na
[documentação GoMMO](https://oldschoolops.com/docs/games/rf/gm-commands/) e na ajuda
embutida no servidor local. Exige a permissão GM correspondente (documentada como GM2).
O painel limita bosses a **uma unidade** e demais monstros a **1–10**.
Use uma área apropriada: a invocação ocorre ao redor do personagem.

Há **155 registros bloqueados** por ambiguidade ou filtro conservador por nome
(guardas, HSK e possíveis atores especiais). O filtro pode reter um mob normal
com “Guard” no nome; não afirma que todos os bloqueados são atores de sistema.
Eles permanecem disponíveis para consulta. Não há botão de remoção global.

Correção da lista enviada: Blink é `0AC07`, não `0A207`, nesta base.
Atalhos de teste: `%heal`, `%neverdie`, `%matchless`, `%beggar`.
Os modos alternam ao repetir o comando. `%fullmiracle` e `%no ...` não são os
nomes usados por esta versão. Nenhum monstro foi invocado durante a implementação.

```powershell
python .\gm-painel\catalogo\gerar_monstros.py
.\gm-painel\build.ps1
```

### Ativar, atualizar ou desativar o painel

Com o RF fechado:

- **Ativar-Painel-GM.cmd** instala a DLL de `gm-painel/build/` no cliente.
- **Desativar-Painel-GM.cmd** desativa a DLL reconhecida deste projeto.
- Reinicie o jogo após qualquer atualização do mod.

O painel usa `cliente-nativo/d3d9.dll`. Outros mods gráficos que utilizem esse
mesmo arquivo podem entrar em conflito. O instalador preserva uma DLL anterior
em `backups/` quando ela difere da DLL atual do painel.

### Ícones e visual

Os ícones são mostrados nas tabelas de Itens e Upgrades, nas recomendações de
equipamento/joias das três raças e na lista de monstros. Passe o mouse sobre
uma imagem para ampliá-la. A janela se ajusta ao espaço disponível e mantém
texto/código junto das imagens; a informação não depende apenas de cor.

Nesta instalação, **52.187 códigos** têm imagem mapeada. Códigos diferentes
podem compartilhar o mesmo desenho. Sem imagem correspondente, aparece um
símbolo de categoria e o tooltip identifica a ausência de imagem real.

O script `gm-painel/tools/preparar_icones.py` reutiliza o extrator oficial,
cruza tabela e `m_nIconIDX` da base de conteúdo e cria `cliente-nativo/gm-assets/`.
Não altera SQLite, arquivos EDF nem sprites originais. A proposta de procurar
assinaturas `DDS ` no SPR não se aplica ao arquivo local: ele contém blocos DXT
com cabeçalhos próprios. Os PNGs são decodificados no painel pelo Windows WIC,
sem acrescentar uma dependência de D3DX para as imagens.

```powershell
.\Preparar-Icones.cmd
# Para reutilizar uma extração existente e incluir miniaturas já renderizadas:
python .\gm-painel\tools\preparar_icones.py --pack downloads/icons-probe --monsters downloads/monster-icons-investigation
```

As imagens ficam exclusivamente no cliente. Não são enviadas ao GitHub.
O extrator pode detectar o EDF cifrado deste cliente comunitário como versão
posterior: os índices usados pelo mod vêm da base do servidor e foram conferidos
por amostragem visual. Clientes e sprites personalizados podem apresentar
diferenças; o nome/código do catálogo continua sendo a referência para o comando.

#### Miniaturas reais de monstros

Foram renderizados **Dagnu, Dagan, Dagon e Blink**, com transparência, usando os
modelos, esqueletos e texturas locais. A associação desses quatro modelos foi
conferida por nome. Não foi criado um conversor universal de Resource.edf nem
se presume uma miniatura real para os outros 1.298 códigos.

Para reproduzir os renders, use Blender 5.3 e uma cópia do importador
[cbb-rf-online-addon](https://github.com/Cardboard-box-a/cbb-rf-online-addon)
(MIT, revisão usada: `02dfdc4f62fac8f266cf4c0ff85c57172b48bcbf`). O script importa
somente os módulos necessários em um processo isolado, sobre cópias dos assets.
Não instala o addon nas preferências do Blender nem edita os hardlinks do cliente.

```powershell
python .\gm-painel\tools\preparar_miniaturas_monstros.py --addon 'C:\Ferramentas\cbb-rf-online-addon' --blender 'C:\Program Files\Blender Foundation\Blender 5.3\blender.exe' --out downloads/monster-icons-investigation
python .\gm-painel\tools\preparar_icones.py --monsters downloads/monster-icons-investigation
```

As texturas PNG são carregadas sob demanda, com cache limitado a 64 MiB,
evicção de entradas antigas e liberação antes do Reset e ao encerrar o dispositivo.
Não se descartam texturas já referenciadas pelo desenho do frame atual.

Com o pacote de imagens presente em `gm-painel/build/gm-assets/`, o teste
automático de texturas pode ser executado com `gm-painel/build.ps1 -TestarTexturas`.
Ele usa uma superfície DirectX oculta, carrega um ícone e o retrato de Dagnu,
testa cache e imagem ausente, faz três resets e compara os pixels recarregados.
Não inicia servidor, jogo, conta ou comandos GM.

#### Voltar ao visual anterior

Antes desta alteração foi salvo um backup privado em `backups/antes-icones-*/`,
com o código anterior em ZIP, a DLL, o catálogo, a configuração visual e hashes.
Feche o RF e execute **Restaurar-Visual-Anterior.cmd** para restaurar os arquivos
do cliente do backup mais recente. O script verifica os hashes e não restaura
bancos, contas ou personagens. A pasta de imagens pode permanecer: a DLL antiga
simplesmente não a utiliza. Para voltar ao mod novo, use `Ativar-Painel-GM.cmd`.

## Pastas e atalhos

```text
RFOffline/
  Preparar-RF.cmd              preparação inicial
  Jogar-RF.cmd                 iniciar serviços locais e jogar
  Iniciar-RF.cmd               abrir o Manager ou portal
  Abrir-Painel.cmd             abrir o portal local
  Ativar-Painel-GM.cmd         instalar/atualizar o mod
  Desativar-Painel-GM.cmd      desativar o mod
  gm-painel/
    src/                      código C++ do painel/proxy DirectX 9
    catalogo/                 catálogo completo, extratores e builds de Accretia
    build/d3d9.dll            mod compilado, 32 bits
    tests/                    ferramentas de teste
    vendor/imgui-1.93.1/      Dear ImGui e sua licença
  tests/                      teste isolado do preparo
  cliente-nativo/              cliente externo, fora do Git
  rf2232-v0.8.2/               servidor externo, fora do Git
  downloads/                  pacotes temporários, fora do Git
  backups/                    arquivos privados, fora do Git
```

Serviços usados nesta instalação:

| Endereço/porta | Uso |
| --- | --- |
| `127.0.0.1:8080` | Portal, cadastro e administração |
| TCP `27800` | Conexão do cliente ao jogo |
| TCP `27801` | Autenticação do launcher |

Os atalhos foram preparados para uso no próprio computador. Rede local,
acesso pela internet e publicação de servidor exigem configuração e testes separados.
Se um `launcher.ini` já existir, o preparo o preserva. Confira se ele aponta
para `127.0.0.1`; o arquivo trazido de outro servidor pode apontar para outro endereço.
Não compartilhe esse arquivo: ele pode guardar credenciais lembradas pelo launcher.

## Manter e transferir seu progresso

**Git guarda o projeto; o backup guarda suas contas e personagens.**
Os bancos e configurações privados ficam fora do repositório por padrão.

Para um backup simples:

1. Saia do jogo e encerre normalmente os serviços pelo GoMMO Manager.
2. Confirme que os processos deste servidor foram encerrados.
3. Copie a pasta inteira `rf2232-v0.8.2/` para um local privado de backup.
4. Para restaurar em outra instalação, use a mesma versão do servidor e mantenha
   seus serviços desligados durante a restauração.

Os bancos estão em `rf2232-v0.8.2/db/`, e as configurações em `settings/`.
Não copie apenas os arquivos `.db` com o servidor ligado: pode haver dados
recentes nos arquivos WAL. Não envie bancos/configurações privadas ao GitHub.
Veja também [Backups do GoMMO](https://oldschoolops.com/docs/backups/).

Uma nova instalação terá suas próprias contas. O limite original de três
personagens por conta não foi ampliado por este projeto.

## Compilar o painel

Para usar a DLL pronta, não é necessário instalar compilador.
Para modificar o código:

1. Obtenha o [LLVM-MinGW 20261202 msvcrt x86_64](https://github.com/mstorsjo/llvm-mingw/releases/tag/20261202).
2. Extraia em `gm-painel/vendor/llvm-mingw-20261202-msvcrt-x86_64/`.
   Deve existir `bin/i686-w64-mingw32-clang++.exe` dentro dessa pasta.
3. Execute:

```powershell
.\gm-painel\build.ps1
```

4. Feche o RF e execute `Ativar-Painel-GM.cmd`.

A compilação gera a DLL de 32 bits e `gm-painel/build/Painel-Teste.exe`, um
ambiente DirectX isolado. O compilador e o executável de teste ficam fora do Git.
A DLL usa Dear ImGui e encaminha as chamadas gráficas para o DirectX do Windows.
O executável original do jogo não é modificado pelo instalador do painel.

## Testes e limites conhecidos

- A instalação original foi jogada no cliente clássico Windows.
- Na versão anterior do painel, `%help`, `%heal` e a criação de um item foram
  aceitos pelo servidor e confirmados no chat do RF real.
- A revisão com catálogo completo, Builds e Upgrades compila e foi instalada.
  O teste DirectX isolado mostrou as recomendações do Striker, as 38 opções
  de upgrade e a busca sem acento retornando as 14 talics.
  Essa revisão ainda precisa de confirmação dentro do RF real.
- Na ampliação para todas as classes, o gerador validou 103 entradas únicas,
  12 sets de cinco peças, os oito perfis, munições e armas de uma mão.
  O host DirectX mostrou a troca entre Striker, Assaulter, Dementer e Battle Leader,
  com linhas de armadura distintas e seções de escudo/suporte para especialistas.
  Equipar e usar cada opção dentro do RF real continua pendente de teste.
- Bellato/Cora: gerador validou os 21 perfis, 24 sets completos, raça/PT,
  ativação, 16 joias e munições. Monstros: 1.302 códigos únicos conferidos,
  limites e bloqueios revisados. O build integrado inicializou no host DirectX.
  Nenhum monstro foi invocado; o uso desses novos equipamentos e invocações no
  RF real ainda precisa de teste. Nenhum banco de jogadores foi acessado pelos geradores.
- Ícones/visual: tema e ícones foram observados no host DirectX. O teste automático
  passou com PNG real de item e retrato de Dagnu, cache, imagem ausente, três
  resets e leitura de pixels idênticos após recarregar, além da liberação final.
  O restaurador também passou em ambiente isolado e rejeitou backup adulterado.
  O fluxo de preparação continua passando. A revisão visual foi instalada;
  a confirmação desta revisão dentro do RF real ainda está pendente.
- O preparo é testado de forma isolada, com pacote oficial e arquivos mínimos
  de cliente fictício. Esse teste não inicia servidor nem jogo e não prova jogabilidade.
- Em 13/12/2026, o teste isolado passou no Windows PowerShell: recusou cliente
  ausente e pacote inválido, extraiu o pacote oficial, instalou launcher/mod,
  gerou configuração local sem senha e preservou dados/configuração na reexecução.
- Uma instalação completa, desde o clone até jogar em outro computador, ainda
  precisa de validação. Não é prometida compatibilidade com qualquer cliente RF.

Executável clássico usado na instalação validada, SHA-256:

```text
b14032812a1db3a7160ec346d2926da1daafffe580ec9bc7b3a2bf8de7ed61c6
```

Para executar o teste do preparo com o pacote já baixado:

```powershell
.\tests\Testar-Preparacao.ps1 -PacoteServidor 'C:\Downloads\rf2232-v0.8.2.zip'
```

## Problemas comuns

| Sintoma | Verificação |
| --- | --- |
| Falta `RF_Online.bin` | Copie o cliente completo diretamente para `cliente-nativo/`. |
| Login não abre o jogo | Confira a versão do cliente e se o launcher aponta para o servidor local. |
| Portal não abre | Inicie os serviços e consulte `rf2232-v0.8.2/logs/`. |
| Porta já está ocupada | Confira se outra instalação do servidor está aberta; não misture as cópias. |
| Painel não aparece | Reabra o RF, pressione Delete e confira a DLL em `cliente-nativo/`. |
| Comando é recusado | Confira o nível GM da conta e a resposta do servidor. |
| Item não aparece | Confira o código, espaço na mochila e se o item está ativo nos dados do servidor. |
| Hash do servidor difere | Não prossiga com outro pacote como se fosse a mesma versão. Consulte a fonte oficial. |

Alertas do antivírus precisam ser avaliados individualmente: um alerta não
comprova falso positivo. O projeto não desativa proteções automaticamente.

## Publicação, créditos e licenças

`.gitignore` usa uma lista de arquivos permitidos. Clientes, bancos, tokens,
credenciais, logs, backups e downloads ficam excluídos. Não use `git add -f`
para incluir arquivos privados. `Exportar-Projeto.ps1` prepara uma cópia separada
com apenas os arquivos selecionados para publicação.

- RF Online e seus assets: respectivos titulares; não incluídos neste repositório.
- [GoMMO / Old School Ops](https://oldschoolops.com/): emulador e launcher externos.
- [Dear ImGui](https://github.com/ocornut/imgui/tree/v1.93.1): licença MIT preservada
  em `gm-painel/vendor/imgui-1.93.1/LICENSE.txt`.
- LLVM-MinGW: ferramenta externa, com suas próprias licenças.

Não foi escolhida uma licença geral para o código próprio. Publicar o repositório
não altera os direitos dos componentes de terceiros nem concede uma licença geral
sobre os arquivos do jogo.
