# Ciclo 2 — Agente 2 (botões/switches/rodas)

Último visual do ciclo 2, sobre o layout do agente 3 e os knobs do agente 1
(contrato respeitado: nenhum centro/tamanho de corpo movido — rockers
45×16, verticais 16×45, GLIDE/DECAY 52×17, rodas nos centros +58/+119;
só os bounds ganharam folga de pintura p/ recesso/sombra). Arquivos
alterados: `Source/PluginEditor.cpp` e `Source/PluginEditor.h` (só a
declaração de `getTextButtonFont`). Screenshot:
`painel-ciclo2-agente2.png`, lido a 100% e em crops 300% (rodas/GLIDE/
DECAY, MIXER/OVERLOAD, CONTROLLERS/MODE, OUTPUT/POWER/PHONES, MODIFIERS),
comparado às referências `image-86e6b306.png` (frontal) e
`image-fc2a4c7f.png` (vintage). Build Release OK (VST3 + Standalone +
snapshot + engine_test), `./build/engine_test` **63/63 ok**, dois
snapshots com md5 idêntico (`b36ecb21…`, desgaste determinístico). Sem
presets/skin; única adição MONO/POLY/UNISON; nada de repo/push.

## 1. Rodas PITCH/MOD. — cilindro fino que some na fenda (§7.1)

Reescrito `drawLinearSlider`: fenda **19,5×118 px** de cantos quase retos
(raio 2,5), preto profundo `#0A0A0B`, sem contorno branco; **face visível
de 14 px** desenhada como tira cuja silhueta **afunila ~30% nas
extremidades** e cujos últimos ~24 px escurecem até sumir (sombra da
borda da fenda) — nada de pílula/semicírculo. Cilindro nas laterais
(centro `#F2EEE3`/`#E9E5D9`, bordas `#9A937F`; amostrado centro
`#E5E1D5`, borda `#AEA795`). **Estrias passo 4 px** na superfície com
contraste baixo (sombra alfa 0,10 + reforço lateral 0,07 + fio claro
0,08 ⇒ ΔL ≈ 8–14, mais visíveis nas laterais curvas) e **passo
comprimindo nas pontas** pelo mapeamento do cilindro
(`y = cy + f(d)`, joelho 36 px + cauda tanh) — foreshortening de verdade,
não persiana. **Ponto Ø4,5 px** acompanhando a rotação pelo mesmo
mapeamento (pitch no centro em repouso, mod embaixo). Poeira nas bordas
internas da fenda (alfa 0,07–0,14), polimento central, amarelamento
desigual e microarranhões verticais determinísticos. Marcas de centro do
pitch discretas ao lado da fenda. Funcionalidade intacta: pitch volta ao
centro ao soltar, mod fica onde parar (comportamento pré-existente, não
tocado).

## 2. GLIDE/DECAY + jacks de footswitch (§7.1)

Rockers brancos empilhados (posições do agente 3) agora com o corpo
rocker novo; **jacks desenhados** no espaço reservado (cx=52,
cy=518/550): anel de metal escuro **Ø21 px**, porca hexagonal sutil com
rotação fixa por jack, arruela, sulco, **furo Ø~8,8 px** com fio de luz
interno, tarnish e poeira na fresta. "ON" abaixo da ponta direita de
cada rocker — estava sendo **coberto pela cama do teclado** no paint
(serigrafia invisível no screenshot do agente 1); agora desenhado depois
da cama, junto aos jacks. Parafusos Ø7,2 px entre as rodas flanqueando
as fendas (altura média e embaixo), como na foto.

## 3. Rockers — degrau real, plástico acetinado (§2.2/§7.5)

Novo `drawRockerBody` compartilhado (horizontais e verticais, mesmo
corpo girado): metade saliente com **sombra projetada sobre a afundada**
(gradiente de ~3,6 px junto à emenda), linha de emenda + fio de luz na
aresta saliente, metade afundada recuando para a sombra da parede do
recesso nas pontas, parede de ponta clara na saliente, brilho acetinado
suave e desigual por semente (sem gloss de UI) e **sem contorno preto
duro** — a definição vem do recesso com poeira na fresta. Tamanho
uniforme mantido (45×16; verticais 16×45; GLIDE/DECAY 52×17), sem ponto
indicador. Cores conferidas na referência: azul amostrado na frontal =
mediana `#92C0C9`; base nova `#8FC3CE` rende metade saliente mediana
**`#99C1C7`** (ciclo 1: `#86A3AC`, cinzento demais); laranja
vermelho-laranja vintage `#E85A1E`; branco creme sem virar cinza na
metade afundada; preto do POWER sem topo cinza de UI.

## 4. POWER / PHONES / OVERLOAD

- **Piloto POWER**: aro Ø11,5 px com lente Ø~7,8 px e glow ≤2 px
  (alfa baixo) — fim da bola vermelha brilhante com halo.
- **PHONES**: aro **Ø23 px** redondo fino (anel prateado acetinado, não
  porca hexagonal cartoon), furo Ø~9,7 px, tarnish/poeira/arranhão.
- **OVERLOAD migrado** para `processor.overloadLevel > 1.0` (agente 4:
  drive do caminho externo, responde mesmo com o switch off; glow
  proporcional ao excesso). Lente apagada quase preta/marrom (amostrado
  `#1F0E08`), aro Ø14 px. O espelho legado `outputLevel` no processor
  ficou intocado (fora do meu escopo; pode ser aposentado pelo agente 4).

## 5. MONO/POLY/UNISON como plástico do painel

Mesmo acetinado dos rockers: selecionado = face laranja saliente com
sombra projetada; não selecionado = face preta afundada com sombra da
parede superior do recesso. **Degrau na base — nenhuma emenda cruza o
texto.** Fonte na escala da serigrafia (9,5 px via `getTextButtonFont`,
antes tamanho padrão de UI) e texto creme (apagado a 78% nos não
selecionados).

## 6. Desgaste do plástico (§4/§7.4)

`drawPlasticWear` reforçado e sem clones (semente fixa por controle):
polimento/oleosidade de dedo em posição variável, dois desbotamentos/
esbranquiçamentos desencontrados, 7 microarranhões curvos curtos
(alfa 0,08–0,13 — os arcos longos liam "desenhados"), marquinha de
unha, **bordas gastas em trechos irregulares** (não fio uniforme),
poeira nas frestas (alfa 0,07–0,14) e variação fixa de cor entre
rockers da mesma cor (±2,5% luminosidade, ±3% saturação). Rodas/jacks/
aros com poeira, tarnish e arranhões próprios. Perceptível a 300%,
invisível a 100% no screenshot geral; md5 idêntico entre snapshots.

## Pendências honestas (para testador/juízes)

- A face da roda (14 px) está no meio da faixa do §7.1 (13–15), mas o
  núcleo claro lê um pouco largo contra a foto (face/fenda 0,72 vs ~0,65
  medidos); se os juízes apontarem, estreitar p/ 13 px ou escurecer mais
  as laterais — um número, sem redesenho.
- Estrias a 300% com NEAREST ainda mostram padrão regular (passo 4 px é
  regular por natureza); o contraste está na faixa ΔL 8–14 do dossiê,
  mas quem quiser menos "persiana" pode baixar a sombra p/ alfa 0,08.
- Bounds dos rockers ganharam +3 px de folga de pintura (corpo e centro
  intactos); área de clique cresce 3 px ao redor — conferido que não
  invade knobs/divisórias vizinhas.
- `outputLevel` (espelho legado) continua no processor sem uso no
  editor; remoção é do agente 4/processor.
