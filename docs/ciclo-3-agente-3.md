# Ciclo 3 — Agente 3 (texturas/materiais): logo, nogueira, teclas, painel

Primeiro visual do ciclo 3 (antes dos agentes 1 knobs e 2
switches/rodas/mixer lines, sequenciais no mesmo arquivo). Arquivo
alterado: só `Source/PluginEditor.cpp`. Layout/proporções aprovados
intocados; knobs/switches fora do escopo intocados. Screenshot:
`painel-ciclo3-agente3.png` (1280×760), lido a 100% e em crops 300%
PIL/NEAREST (plaqueta também 400%, madeira, teclas, painel MIXER,
cheek). Build completo Release OK (VST3 + Standalone + snapshot +
engine_test; warnings restantes pré-existentes do `Engine.h`/JUCE).
`./build/engine_test`: **79/79 ok**, exit 0. Dois snapshots seguidos
com md5 idêntico (`3845bb6e…`, determinístico). Sem presets/skin;
única adição MONO/POLY/UNISON; nada de repo/push.

## 1. Logo da plaqueta lê "moog" (juiz 2: lia "maog")

Causa do ciclo 2: haste final do "m" tangenciando/fundindo com o
primeiro "o" e anéis grossos (traço 5 em caixa 100×40, centros a 18)
estrangulando os contadores em fendas. Geometria nova desenhada em
caixa 90×29 px na plaqueta 128×60 (`drawMoogLogo`):

- Traço monoline 3,2 px (~15% da altura-x de 21 px), terminais redondos.
- "m" de um traço (hastes x=1,6/12,6/23,6, arcos raio 5,5) com **folga
  limpa de ~3 px** até o primeiro "o" e entre o segundo "o" e o "g".
- "oo" = **dois anéis completos** raio 8,8, centros a 16,5 px:
  sobrepostos/cruzados com o pinch em infinito da assinatura, sem
  perder arco e com contador livre de ~13×14 px por anel.
- "g" = anel igual + cauda descendente de laço inferior aberto.
- "MUSIC INC." **branco legível**: fonte 8,5 bold, tracking 0,12, alfa
  0,98 (pixel máximo medido 229, contra 214 da versão regular fina e o
  cinza apagado do ciclo 2); **sem risco atravessando** — os
  risquinhos de uso da plaqueta foram confinados às bordas livres
  (canto superior direito e inferior direito, alfa 0,08–0,10).
- "minimoog" bold 15,5 legível; fundo da plaqueta acetinado gasto
  (gradiente + brilho desigual no canto inferior direito), não preto
  chapado de vetor (juiz 3).

Conferido em crop 400% e a 100%: lê "moog / MUSIC INC. / minimoog".

## 2. Madeira: nogueira de verdade (juízes 2/3: laminada laranja, poros-confete)

Substituído o desenho vetorial de bandas+poros salpicados por
**textura procedural por pixel, cacheada e determinística**
(`woodTexture`, ruído de valor/fbm com semente fixa por superfície):

- **Variação tonal ampla e irregular** ao longo do comprimento: zonas
  marrom-escuras, avermelhadas, cinzentas (dessaturadas) e claras
  acetinadas — nada de laranja uniforme a 100%.
- **Veio longo descontínuo com direção**: streaks alongados (fbm
  esticado ao longo do veio), bandas ondulantes que fundem/somem,
  linhas de veio escuras finas e interrompidas.
- **Poros agrupados nas linhas de veio escuro**: elipses suaves
  alongadas (~4×1 px, queda gaussiana), densas onde o veio é escuro e
  raras nas zonas claras — fim dos tracinhos retangulares salpicados
  por igual a 300%.
- Veio horizontal em testeira/faixa/base, **vertical nas cheeks**;
  cheeks com **chanfro/luz de borda**: gradiente de luz na aresta
  externa fundindo para sombra na interna + fio de luz externo e
  sombra interna de 1 px — não são mais tiras planas.
- Desgaste mantido no limiar: marquinhas de borda, dentinhos nas
  quinas, área fosca de apoio à esquerda da plaqueta, brilho acetinado.

Median­as medidas no screenshot (faixa do dossiê ~#AD6F38,
`#A96A34–#C07030`): faixa **`#AD733D`**, testeira `#AA723D`, base
`#AB713A`, cheek esquerda `#AC703A`, direita `#B5763D`. R p5–p95 da
faixa: 125–196 (ciclo 2: 154–185) — contraste de veio visível a 300%
sem período regular.

**Armadilha encontrada e corrigida (vale para os agentes 1/2):**
`Graphics::setColour()` deixa a opacidade do contexto no alfa da cor;
sem `g.setOpacity(1.0f)` antes de `drawImage`, a textura entra
translúcida (as cheeks entraram a 12% por causa do alfa da poeira
anterior e só "apareciam" sobre as faixas de madeira). Todas as
chamadas de textura (madeira, painel, cama, painel das rodas) resetam
a opacidade — manter isso em qualquer `drawImage` novo.

## 3. Teclas (juízes 2/3: pretas largas/chapadas, brancas bege)

- **Pretas**: `setBlackNoteWidthProportion(0.525)` e
  `setBlackNoteLengthProportion(0.605)`. Medido no screenshot:
  silhueta **21–22 px** em todas as 18 pretas (52–53% do passo de
  41,5; alvo 21–23) e comprimento ~140/232 px = **60,3%** (alvo
  60–63%). Forma por superfícies: laterais chanfradas em gradiente
  transversal contínuo, topo plano levemente inclinado com brilho
  longitudinal acetinado desigual por tecla, face frontal trapezoidal
  com cantos chanfrados e aresta gasta em trechos de alfa baixo —
  **sem contorno interno retangular, sem banda frontal preta e sem
  risquinhos verticais** (microarranhão só em algumas teclas, curto,
  curvo e diagonal, alfa 0,055–0,09).
- **Brancas**: amarelamento rebaixado para **abaixo do limiar a 100%**
  — mancha difusa quente desigual dentro da tecla (alfa 0,10–0,15) em
  ~6 teclas fixas, em vez de blend uniforme de 0,34 na tecla inteira;
  variação de tom por tecla reduzida (×0,45). Medianas por tecla
  medidas: canais dentro de R 230–234 / G 227–231 / B 215–223 — sem
  colunas bege; o amarelamento só se percebe a 300%. Sem banda cinza
  uniforme no topo (sombra de fundo alfa 0,07–0,12 variando por tecla),
  lábio frontal mantido com fio de luz mais macio.

## 4. Painel grafite (juiz 3: "lixa uniforme", riscos retos)

- Micropontilhado uniforme de 6800 pontos substituído por **textura
  casca de laranja multi-escala cacheada** (`panelTexture`: manchas
  largas irregulares + variação média + peel fino + grão, com leve
  variação quente/fria), aplicada ao painel principal, à cama do
  teclado e ao painel das rodas no mesmo material. Área vazia do topo
  amostrada ~`#3D4044`, grafite do dossiê, sem escovado.
- **Riscos retos removidos**: restam 6 micro-riscos curvos, curtos
  (14–22 px), alfa 0,04–0,075, em zonas de uso; oleosidade difusa
  alfa 0,05–0,08 onde a mão trabalha; poeira de fresta mais discreta.
  Desgaste equilibrado com o plástico e determinístico (md5 idêntico
  entre snapshots), invisível a 100%, perceptível a 300%.

## Pendências honestas (para agentes 1/2 e juízes)

- **Agente 1 (knobs)**: tampas em cone "fatia de pizza"/cinza escuro,
  saia do seletor e símbolos WAVEFORM continuam como no ciclo 2 —
  intocados aqui. O painel agora é grafite opaco de verdade (antes a
  textura entrava translúcida sobre fundo escuro); conferir contraste
  das tampas contra o novo fundo ao clareá-las.
- **Agente 2 (switches/rodas/mixer)**: linhas do MIXER de
  EXTERNAL/NOISE ainda flutuam à esquerda do switch (erro apontado
  pelos dois juízes; fora do meu escopo neste ciclo — a linha é
  desenhada no `paint()` junto das demais, x=578–600), rockers com
  contorno duro, laranja "ferrugem", MONO/POLY/UNISON de UI, estrias
  regulares das rodas e rótulos KEYBOARD CONTROL seguem como no
  ciclo 2.
- A madeira a 100% ainda é clara/quente comparada a fotos vintage
  escuras, mas a mediana está na faixa do dossiê e a variação zonal
  quebrou o laminado; se os juízes pedirem mais escura, baixar a
  paleta inteira ~5% sem mexer no contraste do veio.
- "MUSIC INC." em bold 8,5 é um pouco mais pesado que o original;
  foi o preço da legibilidade branca a 100% (regular rendia cinza
  por antialiasing). Se o juiz 3 preferir regular, voltar a fonte e
  aceitar o cinza claro.
- Passo de fileiras 88/102 px e respiros OSC.3 CONTROL/FILTER
  MODULATION abaixo do §7.5 seguem declarados desde o ciclo 2
  (layout aprovado, não mexido).
