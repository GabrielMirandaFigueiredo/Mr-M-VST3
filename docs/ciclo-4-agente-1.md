# Ciclo 4 — Agente 1 (knobs/escalas/símbolos WAVEFORM)

Segundo visual do ciclo 4, sobre texturas/plaqueta "Mr. M" do agente 3
e motor do agente 4. Arquivo alterado: só `Source/PluginEditor.cpp`
(`aluminiumCapTexture`/`drawAluminiumCap`, `drawSkirt` e braço/ponto em
`drawRotarySlider`, símbolos/ticks em `drawKnobScales`). Switches,
rodas, jacks, MODE, madeira, teclas e plaqueta intocados. Layout e
razões §1.4 mantidos: FREQUENCY Ø51 > seletor Ø46 > contínuo Ø40;
tampas 64/37/58%. Screenshot: `painel-ciclo4-agente1.png` (1280×760,
md5 `76466871310fd7723b760a78f75c1f87`), lido a 100% e em crops
300–400% PIL/NEAREST (OSC BANK, MODIFIERS, FREQUENCY e WAVEFORM
isolados) contra a frontal `image-86e6b306.png` e vintage
`image-fc2a4c7f.png`; quatro iterações (contraste do cone, força das
estrias, setor especular, luminância final). Build completo Release
OK com lock (VST3 + Standalone + snapshot + engine_test).
`./build/engine_test`: **84/84 ok**, exit 0. Dois snapshots seguidos
com md5 idêntico (determinístico). Sem repo/push/.vst3 do Windows.

## 1. Tampas de alumínio (P0 do juiz 3: "domo branco de pérola")

Causa-raiz do ciclo 3: mancha gaussiana larga + platô claro (centro
205, máximo 241, acima da tecla branca) e escovado de amplitude
invisível (0,012) — lia plástico polido.

Modelo novo de **alumínio girado no torno** ("spun"), por pixel,
cacheado, supersampling 4×:

- **Cone torneado anisotrópico**: platô central pequeno (r<~0,10, com
  covinha do torno), cunha clara voltada para a luz (dipolo
  `pow(facing,2,1)`) + lóbulo secundário oposto (termo quadrupolar
  `cos2`), quadrantes laterais em prata médio-escuro e especular em
  **cunha radial** (estreito em ângulo, alongado no raio) — sem mancha
  de domo. Chanfro com fio claro só do lado da luz.
- **Escovado radial de verdade**: estrias seguindo o raio
  (espaçamento ~1,4 px na borda em qualquer tamanho de tampa), fase e
  amplitude irregulares por ruído, mais fortes onde o cone reflete,
  sumindo no platô e nas manchas de polimento de dedo; cruzadas com
  **sulcos concêntricos do torneamento** (passo ~1,6 px, fase quebrada
  por ruído). É a textura que lê "metal" a 300–400% nos crops.
- **Luminância abaixo da tecla branca** (medido no screenshot):
  FREQUENCY-2 mediana **121**, p10 108, p90 207, **máximo 223, centro
  132**; CUTOFF mediana 121, máximo 219, centro 137; seletor WAVE3
  mediana 115, máximo 223. Tecla branca mediana medida **224**
  (#E8E5DC nominal). Antes: centro 205, máximo 241.
- **Variação por knob sem clones**: direção da luz ±3,5°, base,
  fase das estrias, polimento, tarnish quente e 4 arcos de arranhão
  quebrados pela semente do id; dither reduzido a 0,006 (juiz 3 lia
  dither como "textura gerada" — estrias/sulcos quebram o banding).

## 2. Saias e ponteiros

- **Seletor** (juiz 3: 12 facetas = raios/spokes): amplitude de faceta
  0,047 → **0,020**, seno achatado (expoente 1,5) e visibilidade só
  onde a luz raspa o cone — facetamento como brilho sutil da
  baquelite cônica, sem raios desenhados. Perfil radial da saia agora
  **interpolado** (passos de ~1,1 px; bandas discretas liam anéis a
  300%). Cone um pouco mais presente (base 0,120, ganho 0,40).
- **Braço ponteiro** (juiz 3: cunha branca larga truncada): base
  0,098R → **0,060R**, ponta fina 0,010R (triangular como o original),
  prata envelhecida `#D9D6CC→#A8A8A0` (não branco), escurece rumo à
  ponta, sulco escuro ao redor, tinta mais gasta (5 falhas). Linha
  gravada na tampa mais fina (0,95 px, alfa 0,62).
- **Contínuo/FREQUENCY**: flautas mais finas (amplitude 0,030/0,024,
  expoente 1,15) — anel estriado legível sem virar engrenagem,
  silhueta quase circular mantida. **Ponto** (juiz 3: alongado lia
  "risco"): quase redondo (radial 0,085–0,095R × tangencial
  0,058–0,068R), dentro do anel, tinta creme envelhecida com falhas —
  lê ponto a 100% e a 400%. Desgaste da baquelite (polimento,
  esbranquiçamento, poeira nas estrias, unha) mantido do ciclo 3.

## 3. Símbolos WAVEFORM (juiz 3: pulsos "fL", tri-serra × serra iguais)

- Serigrafia fina: traço **0,8 px** em caixa 11,5×7 (mesmo tamanho
  relativo), um ciclo por símbolo, centro afastado para raio+10
  (respiro do tick e do título WAVEFORM conferidos).
- **Pulsos centrados** com platôs de **50% (quadrada) / 29% (largo) /
  15% (estreito)** da largura — a largura do platô é a leitura, sem a
  cauda longa de linha de base que lia "fL"/pilha. Os três se
  distinguem a 100% e a 300%.
- **Tri-serra × serra × serra invertida**: tri-serra com pico em 36%
  e queda até 86% (silhueta triangular assimétrica); serra com rampa
  longa até 82% + queda vertical; invertida (só OSC 3) com subida
  vertical à esquerda + rampa descendente. Três silhuetas distintas.

## 4. Escalas e respiros (§7.5)

- Ticks mais finos e curtos (maior 1,15 px até raio+5,0; menor
  0,9 px até +4,2) — respiro numeral × tick sem mover numerais.
- Numerais seguem via `font()` do agente 3 (condensada 0,90):
  8,0 padrão, RANGE 7,5 com apóstrofo menor/rebaixado e "LO" afastado
  (do agente 3, sem regressão); ATTACK/DECAY 7,0 do agente 3 mantido
  (respiro "200"/"5" conferido em crop 300% de MODIFIERS: sem
  colisão, sem "200−5"). Conteúdo inalterado: LO/32'…2', −7…+7
  ímpares, 0–10 pares, CUTOFF −4…+4, TUNE −2…+2, M-SEC./SEC.,
  OSC-3/NOISE; sem leitura digital.
- Linha do MIXER encostando no numeral "2": **não mexida** (é do
  agente 2, como combinado); minhas escalas não colidem com ela.

## Pendências honestas / notas para o agente 2

- A tampa a 400% NEAREST ainda mostra grão fino das estrias (é o
  escovado; a 100–300% lê alumínio). Se o juiz ler "areia", baixar
  `striaeAmp` ~25% ao custo de escovado menos legível — um número.
- Mediana das tampas (~115–121) ficou um pouco mais escura que o
  prata claro das fotos frontais bem iluminadas, em troca de máximo
  (≤223) abaixo da tecla branca e quadrantes escuros de cone; é o
  compromisso contra o "domo de pérola" do juiz 3.
- **Agente 2**: switches/rodas/jacks/MODE intocados. `drawSkirt`
  ganhou perfil interpolado e `facetPow` — se reusar o padrão em
  rodas/rockers, o custo é ~180 fatias × passos radiais por repaint
  do componente (ok no snapshot; conferir arrasto se reusar).
  Serigrafia: `font()` sempre, numeral 7,5–8. A sombra das cheeks e
  o painel grafite uniforme do agente 3 seguem como estavam; o
  contraste das tampas foi calibrado contra esse fundo.
