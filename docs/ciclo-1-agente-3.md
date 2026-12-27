# Ciclo 1 — Agente 3 (texturas dos materiais e proporções)

Escopo: madeira do gabinete, metal do painel, superfícies gerais de
plástico/baquelite, marfim/teclas pretas/feltro, alumínio, plaqueta e
proporções gerais (alturas painel/faixa/teclado, testeira). Knobs (agente 1)
e switches (agente 2) não foram redesenhados; só ajustes mínimos de layout
decorrentes das novas proporções, preservando cores/orientações.
Arquivo alterado: `Source/PluginEditor.cpp` (`.h` intacto).
Screenshot: `painel-ciclo1-agente3.png` (raiz do projeto).
Build Release (VST3 + Standalone + snapshot + engine_test) OK;
`./build/engine_test`: todos os testes passaram. Dois snapshots seguidos
com md5 idêntico (`f0abc4a0…`, desgaste determinístico, sem flicker).
Nota de ambiente: após um restart da VM faltavam headers X11; instalei
`libxrandr-dev libxinerama-dev libxcursor-dev libxcomposite-dev xvfb`
via apt para compilar (nada disso é dependência nova do projeto).

## Proporções aplicadas (janela 1280×760, dossiê §3.4)
- Testeira de madeira acima do painel: 0–34 px (4,5%), com 3 parafusinhos
  escuros (antes: moldurinha fina, sem testeira).
- Painel de knobs: 34–414 px = 380 px (50%; antes 456 px, 60%).
- Faixa de madeira com plaqueta: 414–528 px = 114 px (15%; antes 52 px, 7%).
- Teclado + rodas: 528–732 px = 204 px (27%; antes ~164 px, 22%).
- Base de madeira: 732–760 px (28 px). Cheeks laterais contínuas de 28 px
  com veio vertical.
- O alvo do dossiê (painel ~40%, teclado ~30%) pediria knobs/escalas bem
  menores que os dos agentes 1/2; 50/15/27 é o compromisso que mantém
  escalas e rótulos legíveis sem redesenhar knobs/switches. Diâmetros
  reduzidos ~12% mantendo as razões do §1.4: FREQUENCY 60 > seletor 54 >
  contínuo 47 (antes 68/61/53). Linhas do painel em y=110/226/343.
- Rodas PITCH/MOD.: 44×104 px (~55% da altura do painel das rodas, antes
  78 px); GLIDE/DECAY acima, como estavam.

## Materiais e paleta (valores aplicados; mediana amostrada no screenshot)
- **Madeira** (nogueira acetinada): degradê `#C07A3A → #B17036 → #A96A34 →
  #9C6130`; bandas largas alfa 0,05–0,10, veios finos quase retos alfa
  0,04–0,13 (antes: base ~`#4B3017` com veio ondulado dramático), poros
  alfa 0,04–0,10, brilho acetinado difuso alfa 0,055, chanfro suave.
  Mediana no screenshot: faixa `#AE7037`, testeira `#C07C3F`, cheek
  `#A96A34` — dentro da faixa do dossiê (`#A96A34–#C07030`).
- **Painel** (grafite): degradê `#3A3D40 → #33363A → #2B2E31` (antes preto
  escovado `#121213`), textura micropontilhada fina (5.200 pontos, alfa
  0,016–0,038, claro/escuro), **sem escovado horizontal**, luz suave de
  cima, vinheta reduzida (0,16), bordas laterais com fininha faixa de
  alumínio claro (`#9AA0A3` alfa 0,45). Mediana amostrada `#3D4043`.
  Cama do teclado/painel das rodas no mesmo grafite (`#33363A→#26292C`,
  `#36393D→#2B2E31`) com o mesmo micropontilhado.
- **Serigrafia**: branco-creme `#F0EADC`; títulos de seção/FILTER/LOUDNESS/
  OSCILLATOR em peso regular (sem bold), títulos na base das colunas,
  divisores alfa 0,72, linhas do MIXER alfa 0,50. Parafusos prateados
  brilhantes do painel removidos; restam parafusinhos escuros com tarnish
  na testeira (3) e nos cantos do painel das rodas (4).
- **Teclas brancas**: branco quente quase neutro `#EFEDE8 → #E0DDD4`
  (mediana `#E7E5DD`; antes amarelo-creme `#EFE4C4` com veio desenhado —
  veio removido), acetinadas, separações finas, **sem rótulos C2–C5**.
- **Teclas pretas**: comprimento 62% e largura 58% da branca
  (`setBlackNoteLength/WidthProportion`; antes ~78% de comprimento),
  corpo acetinado `#3D3D3F→#141415`, face superior chanfrada, sem brilho
  espelhado.
- **Feltro vermelho removido**: atrás das teclas só linha escura de sombra
  (3 px) + fio de poeira alfa 0,08.
- **Plaqueta**: 141×64 px = **2,2:1** (antes 148×44, 3,4:1), centrada
  verticalmente na faixa, margem direita ~40 px (≈1 tecla branca), preto
  acetinado `#2C2C2E→#161618`, "moog" 27 pt / "MUSIC INC." 8 pt espaçado /
  "minimoog" 18 pt bold.
- **Alumínio/hardware**: aros de OVERLOAD/PHONES/piloto e parafusos um tom
  mais foscos (`#B8B8B8/#D8D8D8 → #525252/#5C5C5C`) com tarnish; tampas dos
  knobs intocadas (agente 1).

## Pendências do agente 2 resolvidas via proporção
- **OVERLOAD à direita do EXTERNAL INPUT VOLUME** (centro x=802, rótulo
  acima), como no original — antes à esquerda do knob.
- **Faixa do POWER alargada**: divisor em x=1212, faixa de 40 px (antes
  27 px), rocker 22×48, rótulo POWER 7,5 pt sem encostar, piloto acima.
- **Rockers de MODIFIERS maiores**: 46×21 (antes 44×20); verticais
  OSC.3/WHITE-PINK/POWER 22 px de largura (antes 20). MAIN OUTPUT 40×20
  (knob de saída deslocado 4 px para a escala não colidir).
- Escalas/rótulos conferidos no screenshot e em crops 3× (MIXER/OVERLOAD,
  faixa/plaqueta): nenhuma escala coberta; `LO` do OSC 3 visível.

## Desgaste realista (bem cuidado, determinístico — dossiê §4)
Semente fixa em tudo (`noise1`/`rnd01` com índices fixos); nada de
`rand()` por repaint (md5 idêntico entre screenshots). Critério:
invisível a 100%, perceptível a 200–300% (conferido em crops 3×).
- **Painel**: oleosidade difusa alfa 0,032–0,045 abaixo do CUTOFF, nos
  rockers do MIXER, KEYBOARD CONTROL e PHONES/VOLUME; 7 riscos retos
  finíssimos alfa 0,025–0,06; poeira alfa 0,04–0,10 na junção inferior
  com a madeira. (Micro-riscos em arco ao redor dos knobs: agente 1.)
- **Serigrafia**: títulos alfa 0,93, "ON" alfa 0,86 com um deles
  (KEYBOARD CONTROL 1) mais desbotado (0,68); escalas já tinham
  desbotamento desigual do agente 1.
- **Madeira**: 8 risquinhos claros alfa 0,08–0,15 só nas bordas/cantos de
  cada superfície (seguindo o veio em ângulo raso), 3 dentinhos escuros
  nas quinas inferiores, área de brilho mais fosca alfa 0,055 na faixa
  central (onde a mão apoia), marquinhas nos cantos das cheeks.
- **Teclas brancas**: ~1 em 5 teclas (fixas por nota) levemente mais
  quente (`#F0EEE6→#E4E0D2`), variação tonal alfa 0,015–0,035, polimento
  difuso na metade frontal, microfissura capilar alfa 0,08 só em 3 teclas
  fixas (MIDI 53/67/76), poeira na fresta do fundo.
- **Teclas pretas**: fio de luz gasto nas arestas (alfa 0,13 lateral,
  0,20 na frente), polimento desigual alfa 0,05–0,10, 3 microarranhões
  fixos por tecla alfa 0,04–0,09.
- **Plaqueta/hardware**: risquinhos alfa 0,06–0,11, brilho acetinado
  desigual, poeira ao redor da plaqueta/PHONES, tarnish nos aros e
  parafusos. (Plástico dos rockers/rodas e baquelite: agentes 1/2.)
- Evitado conforme §4.2: bubbling, gouges, amarelo forte, grão uniforme,
  desgaste simétrico ou onde a mão não alcança.

## Pendências honestas
- Painel em 50% da altura (alvo ~40%) e teclado em 27% (alvo ~30%):
  fechar a diferença exige encolher knobs/escalas além do ajuste mínimo
  permitido neste escopo — decisão para o ciclo 2/juízes.
- Colunas horizontais mantidas (OSCILLATOR BANK mais larga e OUTPUT mais
  estreita que o §3.4); MAIN OUTPUT (40×20) e rockers de MODIFIERS
  (46×21) ainda um pouco menores que os de 52×22 do MIXER/CONTROLLERS.
- GLIDE/DECAY lado a lado acima das rodas (não empilhados com jacks de
  footswitch do vintage) — herdado do agente 2, sem espaço no painel
  esquerdo atual.
- Logo "moog" continua texto com kerning fechado, não o desenho
  interligado original (herdado do agente 2).
- A madeira lê um pouco "limpa/laminada" a 100% (veio bem sutil, como no
  original bem cuidado); se os juízes acharem plana demais, o próximo
  passo é +contraste de veio, não escurecer a base.
