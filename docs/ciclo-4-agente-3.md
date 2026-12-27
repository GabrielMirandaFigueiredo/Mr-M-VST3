# Ciclo 4 — Agente 3 (texturas/materiais/plaqueta/teclas/serigrafia)

Primeiro visual do ciclo 4 (antes dos agentes 1 knobs e 2
switches/rodas/jacks/MODE, sequenciais no mesmo arquivo). Arquivo
alterado: só `Source/PluginEditor.cpp`. Knobs, switches, rodas, jacks
e botões MODE intocados (exceto o estilo global de fonte, que é meu —
ver §3). Screenshot: `painel-ciclo4-agente3.png` (1280×760, md5
`527367d61231c1e30d17bbda6fede4a8`), lido a 100% e em crops 300%
PIL/NEAREST (madeira, plaqueta, teclas, OSC, MODIFIERS, cheek), com
duas iterações de correção (o "r" da plaqueta lia "p" na 1ª versão;
ombro da tecla preta ainda lia risquinho vertical). Build completo
Release OK com lock (VST3 + Standalone + snapshot + engine_test;
warnings restantes pré-existentes de `Engine.h`/JUCE).
`./build/engine_test`: **84/84 ok** (o agente 4, em paralelo, já
tinha acrescentado testes), exit 0. Dois snapshots seguidos com md5
idêntico (determinístico). Sem repo/push/.vst3 do Windows.

## 0. Plaqueta "Mr. M" (mudança nova de Gabriel, prioridade)

- Removidos "moog", "MUSIC INC." e "minimoog" da plaqueta (grep no
  `PluginEditor.cpp`: nenhum dos três textos resta). Projeto/plugin
  não renomeados; nenhum outro texto alterado por isto.
- **"Mr. M" desenhado vetorialmente** (`drawMrMLogo`, caixa 95×30 px
  centrada na plaqueta 128×60): mesmo estilo do logo anterior —
  letras branco-creme `#EDEAE2`, traço monoline grosso (4,4 px ≈ 20%
  da cap-height de 22 px), terminais e cantos arredondados. "M" =
  hastes + V central com cantos superiores arredondados; "r" = haste
  + ombro curto e aberto no topo (arco fechado lia "p" — corrigido e
  conferido em crop 300%: lê **"Mr. M"** a 100% e a 300%); ponto =
  disco cheio, com espaço visível antes do segundo "M".
- **Acabamento acetinado gasto** (juiz 3: vetor limpo demais): fundo
  com 4 manchas irregulares claras/escuras, grão fino determinístico
  (260 pontos), risquinhos rasos nas bordas, cantos gastos, desgaste
  leve sobre as letras (46 pontinhos escuros esparsos) e sombra
  inferior — plaqueta bem cuidada, não nova. Mediana da plaqueta
  `#1F1F22`.

## 1. Madeira (juiz 3: clara/laranja, veio "motion-blur" laminado,
poros em fileiras, cheeks chapadas)

- **Paleta nogueira escura e fria**: stops de `#B0743D` (mediana do
  ciclo 3) para marrom-café→castanho dessaturado (B/R mais alto,
  menos laranja). Medianas medidas: faixa **`#7B5637`**, testeira
  `#815A39`, base `#6F4F33`, cheek esquerda `#754F30`, direita
  `#7E5534` (antes ~`#B0743D`/`#AF7339`). R p5–p95 da faixa: 95–146 —
  variação zonal ampla mantida, sem laranja uniforme a 100%.
- **Veio descontínuo, sem motion-blur**: anisotropia do ruído reduzida
  (streak 150×6,5 → 64×5,2 e peso menor no tom), frequência das bandas
  modulada por ruído (sem período mensurável), warp mais forte,
  linhas de veio por bandas + cristas de ruído alongado que nascem e
  somem, variação transversal que quebra o esticado.
- **Poros sem grade**: substituídas as células 9×3 (fileiras de
  tracinhos a 300%) por campo de ruído alongado limiarizado em duas
  escalas — manchas curtas irregulares agrupadas onde o veio é escuro,
  raras nas zonas claras, borda difusa.
- **Cheeks com espessura**: três planos (face lateral externa escura
  ~5 px, face frontal, chanfro interno em sombra), fio de luz na
  quina e **sombra projetada** de 8 px sobre painel/teclas junto à
  aresta interna. Parafusos da testeira menores (r 4,0 → 3,1) e
  discretos. Brilho acetinado da madeira reduzido (0,055 → 0,032).

## 2. Teclas (juiz 3: pretas retângulos-clone, brancas degradê clonado)

- **Pretas redesenhadas por planos**: laterais chanfradas com volume
  (esquerda pega luz, direita em sombra), ombros, **topo inclinado**
  trapezoidal (claro atrás `#3D3D44` → escuro na aresta frontal) e
  **face frontal trapezoidal alta** (12,5–15,5 px) com aresta gasta
  em trechos com falha; cantos frontais chanfrados a 45° (não arco
  de UI). **Variação determinística por tecla**: tom (±8%), largura
  do chanfro (2,7–3,6 px), altura da frente, posição/intensidade do
  brilho longitudinal, polimento e microarranhão diagonal em algumas
  — sem clones idênticos a 300% e **sem risquinhos verticais**
  (o fio do ombro virou trecho curto e inclinado, alfa menor).
  Silhueta medida a y=620: **21–22 px** nas 18 pretas (52–53% do
  passo), comprimento ~60% inalterado; 44 teclas, sem feltro, sem
  rótulos.
- **Brancas**: tom, queda do degradê, posição do brilho, curvatura
  transversal e altura do lábio frontal (4,4–5,6 px) variam por
  tecla; **separadores legíveis** (sulco: penumbra + sombra de 1,4 px
  a 0,38 + fio claro à esquerda). Amostra mediana `#E6E3DA`, sem
  colunas bege; amarelamento segue abaixo do limiar a 100%.

## 3. Serigrafia (juiz 3: sans genérica grande/espaçada, "UI desenhada")

- **Estilo adotado (para os agentes 1/2 usarem igual)**: grotesca
  tipo Helvetica/Univers aproximada sem embutir fonte —
  `font()` aplica **escala horizontal 0,90** sobre a sans do sistema;
  tinta `kCream` levemente mais gasta (`#E9E2D1`). **Usar sempre
  `font()`** (nunca `Font` direto) em escalas/símbolos/ON. Tamanhos:
  título de seção **15** (era 16, tracking 0,04→0,02), subtítulo
  10,5–11, rótulo de knob **8,5** (longo 8,0; tracking 0,06→0,03),
  rótulo de switch 8,0/7,2, PITCH/MOD./MODE 8,5, PHONES 8,0.
  Numeral de escala: manter 7,5–8 (os de ATTACK/DECAY e RANGE já
  foram a 7,0/7,5, ver abaixo).
- **"200−5" de MODIFIERS**: "200" e "5" afastados angularmente dos
  vizinhos (posições 0,19→0,225 e 0,81→0,775, com leve escalonamento
  vertical) e fonte 7,5→7,0 — respiro entre glifos vizinhos nas duas
  fileiras, conferido em crop 300%.
- **Apóstrofos de RANGE**: menores (6,5), rebaixados e encostados no
  numeral (não flutuam destacados). **"LO"**: afastado radialmente
  (+13 px do raio; demais rótulos +10,5) — o tick não atravessa mais
  o glifo.
- Não mexidos (são dos agentes 1/2): símbolos WAVEFORM, demais
  numerais/ticks das escalas, linhas do MIXER, dígitos "1"/"2" do
  KEYBOARD CONTROL. Atenção: `font()` também afeta o texto dos
  botões MODE (condensado 0,90) — tamanho/cor deles seguem do
  agente 2.

## 4. Painel grafite (juiz 3: gradiente de vinheta + casca uniforme)

- **Sem gradiente vertical**: `panelTexture` ignora o eixo Y
  (top==bottom nas três chamadas: painel `#34373B`, cama `#2F3236`,
  painel das rodas `#313438`) e foram removidos a luz superior e a
  vinheta radial do `paint()`. Mediana medida: topo `#34383D`, base
  `#32363B` (antes `#3D4144`→`#282C30`).
- **Casca-de-laranja irregular**: o peel é modulado por manchas
  largas (zonas mais lisas × mais rugosas), com manchas/médio/grão
  multi-escala — metal fosco pintado, sem textura uniforme sintética.

## 5. Desgaste

Determinístico e sutil nos meus materiais, equilibrado com o
plástico: madeira (marquinhas de borda, dentinhos, área fosca),
painel (oleosidade, micro-riscos curvos, poeira de fresta — mantidos
do ciclo 3), teclas (polimento desigual, aresta gasta, amarelamento
sutil) e agora também a plaqueta (grão, manchas, tinta gasta), que
era o material "novo" apontado pelo juiz 3 junto das tampas (tampas
são do agente 1).

## 6. Alturas/proporções — não mexidas (documentado)

Desvios de até 1,4 pp vs. foto (testeira 48/painel 312/faixa
124/teclado 244/base 32) e passo de fileiras 88/102 **seguem como
estão**: corrigir exigiria encolher o painel para ~301 px e
re-espaçar as três fileiras, o que quebra os respiros do §7.5 nos
envelopes atuais de knob+escala+rótulo (o dossiê §7.2 já registra
312 px como compromisso deliberado) e afetaria os agentes 1/2 no
meio do ciclo. Colunas exatas do §7.2 preservadas.

## Pendências honestas / notas para os agentes 1 e 2

- **Agente 1 (knobs)**: tampas de alumínio (domo de pérola sem
  escovado radial), saia do seletor com raios de faceta, símbolos
  WAVEFORM e demais numerais seguem como no ciclo 3 — intocados. O
  painel agora é grafite uniforme `#34373B` sem vinheta: conferir
  contraste das tampas contra esse fundo. Serigrafia: usar `font()`
  (condensada 0,90) e numeral 7,5–8 para casar com os rótulos novos.
- **Agente 2 (switches/rodas/jacks/MODE)**: rockers bicolores,
  rodas-cápsula, GLIDE/DECAY, jacks hexagonais, piloto/PHONES, MODE
  50×22, linhas do MIXER encostando no "2" e dígitos "1"/"2" dentro
  da coluna MIXER seguem como no ciclo 3. A sombra projetada das
  cheeks (8 px nas bordas x=26–34 e 1246–1254, desenhada no
  `paint()`, atrás dos componentes) já está no lugar — não duplicar.
  Rótulos ON/KEYBOARD CONTROL/PINK/POWER já estão no estilo novo via
  `font()`; se mexer em tamanhos, manter a escala do §3 acima.
- A madeira a 300% ainda mostra algum esticado horizontal do veio
  (é veio, afinal), mas sem fileiras de poros nem período regular;
  a 100% lê nogueira escura/fria, não laminado claro. Se o juiz
  pedir mais clara (fotos vintage de Gabriel são mais claras que
  isto), subir a paleta inteira ~8% sem mexer no contraste.
- A fonte continua sendo a sans do sistema condensada — no Windows
  do Gabriel o desenho dos glifos muda um pouco (Segoe UI vs. DejaVu
  aqui), mas escala/tamanhos/tracking são os mesmos.
