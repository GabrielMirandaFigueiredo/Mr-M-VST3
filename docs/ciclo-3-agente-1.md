# Ciclo 3 — Agente 1 (knobs/escalas)

Segundo visual do ciclo 3, sobre as texturas do agente 3 (painel grafite
opaco de verdade). Layout/posições/tamanhos intocados (FREQUENCY Ø51,
seletor Ø46, contínuo Ø40; tampas 64/37/58%). Arquivo alterado: só
`Source/PluginEditor.cpp` (`aluminiumCapTexture`/`drawAluminiumCap`,
`drawSkirt` dentro de `drawRotarySlider`, braço/ponto, símbolos de
WAVEFORM e apóstrofos de RANGE em `drawKnobScales`). Screenshot:
`painel-ciclo3-agente1.png` (1280×760, modo 0), lido a 100% e em crops
300% PIL/NEAREST (OSC BANK, MIXER, MODIFIERS, OUTPUT). Build completo
Release OK (VST3 + Standalone + snapshot + engine_test; warnings só os
pré-existentes de JUCE/Engine). `./build/engine_test`: **79/79 ok**,
exit 0. Dois snapshots seguidos com md5 idêntico
(`8f8ad9cf48d5356512513df2f90d230d`, determinístico). Sem presets/skin;
única adição MONO/POLY/UNISON; nada de repo/push.

## 1. Tampas de alumínio: prata brilhante, sem cone "fatia de pizza"

Causa-raiz do ciclo 2: 160 cunhas angulares convergindo ao centro com
base 0,54 e matiz ± (azul quando o sorteio era negativo) — ápice pontual,
setor claro triangular, mediana medida 105–110 (cinza escuro, azulado em
alguns knobs) contra o prata claro das fotos.

Desenho novo **por pixel, cacheado e determinístico**
(`aluminiumCapTexture`, supersampling 3×, mesma técnica da madeira/
painel do agente 3; `setOpacity(1.0f)` antes do `drawImage`):

- **Sem ápice**: a variação angular é multiplicada por peso que nasce em
  zero no centro e só chega a 1 a ~60% do raio — centro é um platô suave,
  nenhum setor converge para um ponto.
- **Especular suave e largo**: lóbulo angular amplo (expoente 1,12) +
  mancha gaussiana larga deslocada para a luz (alto-esquerda); lado
  oposto em prata médio, nunca cinza escuro. Chanfro de borda com fio
  claro do lado da luz e reflexo secundário estreito no oposto.
- **Matiz neutro**: R≥G≥B por 0–5 níveis (prata levemente quente), fim
  do azul-acinzentado. Medido no screenshot contra o painel grafite
  opaco novo (~#3B3F44 amostrado): medianas CUTOFF **163/162/161**,
  EMPHASIS 165/163/160, FREQUENCY-2 **164/162/159**, tampa do seletor
  155/154/153, VOLUME 164/162/159, PHONES 160/160/160; p10 ~120–128
  (lado oposto), p90 ~204–212, máximo ≤239 só no fio da borda — abaixo
  do branco das teclas, elemento claro do painel como nas fotos.
- **Variação por knob sem clones**: direção da luz ±10°, base, ganho,
  sombra, calor, mancha e arranhões pela semente fixa do id (CUTOFF ×
  EMPHASIS × VOLUME leem diferentes a 300%, mesma luz geral).
- Textura de metal a 300%: escovado radial fino + anéis de torneado de
  poucos níveis, tarnish difuso, perda de brilho desigual, 4 arcos
  concêntricos curtos e quebrados de pontas afiladas e **dither
  determinístico** que quebra o banding de quantização do platô (sem
  ele aparecia um anel de banda a 300% NEAREST na tampa do FREQUENCY).

## 2. Seletor: saia cônica facetada legível, ponteiro lê a 100%

- Cone reforçado (base 0,128, ganho 0,42, perfil radial com rampa forte
  no meio): medido no anel da saia, luminância p10/p50/p90 ≈ **21/38/100**
  — volume claro à esquerda/alto, quase preto no oposto; fim do disco
  preto plano.
- **12 facetas moldadas** (platô largo, transição mais rápida que o seno,
  amplitude 0,047 modulada pelo perfil radial e pela luz, presas ao
  corpo): legíveis a 100% e a 300% como planos de baquelite, silhueta
  circular, sem fatias de pizza. `drawSkirt` ganhou expoente/sombra
  parametrizáveis e a moldagem vale também para as flautas.
- **Braço ponteiro**: base um pouco mais larga, **ponta truncada** (não
  some em ponta fina), face mais clara (#FAF8F2→#C6C6C1), escurecimento
  rumo à ponta reduzido (0,28→0,16), contorno firme e tinta menos comida
  pelas falhas de desgaste. Linha gravada na tampa clara com sulco mais
  firme (alfa 0,74), alinhada ao braço. Tampa **37%** mantida; posição
  lê a 100% nos 6 seletores do screenshot.

## 3. Contínuo/FREQUENCY: ponto até a borda, anel estriado fino

- Anel preto com mais volume (base 0,095, ganho 0,30) e flautas moldadas
  (contínuo 18, amplitude 0,042; FREQUENCY 36, 0,034), silhueta rasa
  (1,0%/0,6% do raio) — estria legível ao redor do disco prata, sem
  engrenagem. Tampas **58%/64%** mantidas.
- **Ponto branco alongado até a borda**: contínuo centro 0,855R ± 0,135R
  (chega a 0,99R), FREQUENCY 0,84R ± 0,15R; tinta mais cheia (alfa 0,96)
  e falhas de desgaste menores. Posição lê contra a escala a 100%.

## 4. Símbolos WAVEFORM e apóstrofos de RANGE

- **Um ciclo por símbolo** em caixa 11×7,5 px, **traço fino de 0,9 px**
  com alfa cheio da tinta (antes 10×7, traço 1,05, dois ciclos nos
  pulsos — liam "on"/pilha de retângulos). Agora: triangular simétrica;
  tri-serra **assimétrica** (pico deslocado, queda íngreme); serra de
  rampa longa + queda vertical; serra invertida só no OSC 3 (subida
  vertical + rampa descendente); quadrada com platô único; **pulso largo
  = platô único de 29%, pulso estreito = espigão único de 15%** — os
  três de rampa e os dois pulsos se distinguem a 100%.
- **Apóstrofos colados**: 32'/16'/8'/4'/2' desenhados como bloco único,
  com o ' encostado na largura real do numeral (sem o avanço cheio da
  fonte que o fazia flutuar), centrados no tick.
- Respiros conferidos nos crops: símbolo mais alto ~9 px abaixo do
  título WAVEFORM, símbolos laterais livres da saia, rótulos de RANGE
  livres do título e da divisória, zero colisões novas. OSC.3 CONTROL /
  FILTER MODULATION seguem como estavam (layout/agente 2; nenhum
  controle movido).

## 5. Desgaste equilibrado e determinístico

Baquelite: polimento de fio de borda um pouco mais presente (alfa 0,19),
microarranhões curtos, esbranquiçamento, oleosidade, poeira e marquinha
de unha como no ciclo 2. Alumínio: tarnish/arcos/perda de brilho dentro
da textura da tampa. Tudo perceptível a 300%, invisível a 100%, md5
idêntico entre snapshots. **`volumePhones` entrou nos knobs bem usados**
(micro-riscos em arco + oleosidade no painel ao redor), junto de CUTOFF,
VOLUME principal, seletores, FREQUENCY e volumes do MIXER — a semente
nova do id não o deixava mais de fora.

## Pendências honestas (para agente 2 e juízes)

- **Agente 2 (switches/rodas/mixer)**: intocado aqui — linhas do MIXER
  de EXTERNAL/NOISE flutuando à esquerda do switch, rockers com contorno
  duro, laranja, MONO/POLY/UNISON, estrias das rodas e rótulos KEYBOARD
  CONTROL seguem como o agente 3 deixou.
- A tampa do FREQUENCY é a superfície clara maior do painel; a 300%
  NEAREST ainda se percebe um arco de desgaste/mancha em alguns knobs
  (é desgaste, não ápice), e o grão do dither aparece como textura fina
  de metal — se os juízes lerem "areia", baixar o dither de 0,014 para
  ~0,009 ao custo de algum banding.
- Facetas do seletor estão no ponto "legível a 100%"; se os juízes
  acharem raios demais a 300%, é baixar `modAmp` de 0,047 para ~0,04 —
  um número, sem redesenho.
- Passo de fileiras 88/102 px e respiros OSC.3 CONTROL/FILTER
  MODULATION abaixo do §7.5 seguem declarados (layout aprovado).
