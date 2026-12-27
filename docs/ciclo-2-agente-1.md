# Ciclo 2 — Agente 1 (knobs/escalas)

Segundo visual do ciclo 2, sobre o layout/proporções do agente 3 (contrato
respeitado: nenhuma posição/tamanho movido — FREQUENCY Ø51, seletor Ø46,
contínuo Ø40). Arquivo alterado: só `Source/PluginEditor.cpp`
(`drawAluminiumCap`, `drawBakeliteWear`, `drawRotarySlider`, símbolos de
WAVEFORM em `drawKnobScales`). Screenshot: `painel-ciclo2-agente1.png`,
lido a 100% e em crops 300% (OSC BANK, MIXER, MODIFIERS). Build Release OK
(VST3 + Standalone + snapshot + engine_test), `./build/engine_test`
**63/63 ok**, dois snapshots com md5 idêntico (`f7b12788…`, desgaste
determinístico). Sem presets/skin; única adição MONO/POLY/UNISON; nada de
repo/push.

## Diagnóstico do estado do agente 3 (crops 300%)

Três causas-raiz, todas de técnica de desenho, não de tamanho:

1. **"Vinil" no seletor**: anel concêntrico desenhado a 0,60 do raio
   (ombro da saia) + arcos de desgaste longos e concêntricos + gradiente
   linear chapado → disco plano com sulcos.
2. **"Engrenagem" no contínuo/FREQUENCY**: 36 raios radiais retos de
   1,3 px alternando luz/sombra sobre o anel → dentes de engrenagem/relógio,
   mesmo com silhueta rasa.
3. **Tampa "bola perolada" clonada**: gradiente radial fixo branco no
   alto-esquerda dominava o cone; todas as tampas liam iguais e estouradas
   no centro. Bônus: a luz estava no ângulo errado (convenção 0 = 12h;
   `-2,25 rad` é baixo-esquerda, não alto-esquerda) em saia, desgaste e cone.

## O que mudou

- **Saia/anel por células angulares × radiais** (`drawSkirt`, 120 fatias):
  a luminosidade segue a inclinação da superfície cônica em relação à luz
  fixa do alto-esquerda (`-0,85 rad`), com perfil radial (platô junto à
  tampa → rampa cônica de reflexo forte → chanfro da borda) e modulação
  presa ao corpo do knob. É o volume do cone sem nenhum anel desenhado.
- **Seletor**: 12 facetas largas como variação de brilho (silhueta
  circular), tampa **37%**, sombra de ombro só junto à tampa, **braço
  ponteiro triangular fino** (base ≈1/6 do raio) da tampa até a borda, com
  sulco de sombra, face metálica clara com gradiente transversal e
  escurecimento rumo à ponta; **linha gravada na tampa** (sulco escuro +
  fio claro ao lado) alinhada ao braço. Sem cunha larga, sem anéis.
- **Contínuo Cosmo**: tampa **58%**, ondulação rasa de verdade —
  silhueta com amplitude de **1,0% do raio** e 18 flautas só como variação
  de brilho presa ao knob (zero raios desenhados). **Ponto branco alongado
  no sentido radial, chegando perto da borda** da saia, com falhas fixas
  na tinta.
- **FREQUENCY**: disco **64%** de alumínio torneado, anel preto estriado
  fino (36 estrias, amplitude de silhueta 0,6%) claramente visível ao
  redor, ponto branco alongado até perto da borda, escala −7…+7 ímpares.
- **Tampa de alumínio escovado radial** (`drawAluminiumCap` reescrito):
  luminosidade varia sobretudo com o **ângulo** (160 fatias): setor claro
  voltado para a luz, cinza médio no oposto, fio de reflexo secundário na
  borda contrária — cone com ápice no centro, como o "spun aluminium"
  real. Base cinza-prata (não branca estourada), leve domo/chanfro,
  estrias radiais irregulares de alfa baixo (textura a 300% sem virar
  raios), tarnish e arcos concêntricos **curtos e quebrados**. **Cone,
  ganho, luminosidade-base, matiz, estrias e desgaste variam por knob**
  (semente fixa do id: ângulo ±15°, ganho ±12%) — fim das tampas-clone,
  conferido nos crops (CUTOFF × EMPHASIS × VOLUME leem diferentes).
- **Desgaste do baquelite/alumínio** (bem cuidado, determinístico por
  knob): polimento de dedo no fio da borda do alto-esquerda (ângulo
  corrigido), esbranquiçamento difuso, oleosidade quente embaixo,
  microarranhões **curtos** com raios desencontrados (arcos longos
  concêntricos = vinil, removidos), poeira nas estrias, marquinha de
  unha, tinta do ponteiro/ponto gasta, tarnish + arranhões circulares
  quebrados nas tampas. Perceptível a 300%, invisível a 100% no
  screenshot geral.
- **Símbolos de WAVEFORM como serigrafia**: caixa fixa 10×7 px numa grade
  de 0,5 px, traço uniforme de 1,05 px com junções mitradas e pontas
  retas, um ciclo por símbolo, pontos em grade consistente — sem traço
  "à mão" a 300%. Serra invertida só no OSC 3; pulsos de **29% e 15%**
  mantidos.

## Escalas/colisões (conferência, layout do agente 3 mantido)

Zero colisões nos crops 300%: símbolos de WAVEFORM livres do título nos
3 osciladores; sem "5200" (ATTACK "200" × DECAY "5" separados nas duas
fileiras de MODIFIERS); "0" do TUNE e do CUTOFF livres dos rótulos;
LO/32'/16'/8'/4'/2', −7…+7 ímpares, 0–10 pares, CUTOFF −4…+4,
M-SEC./SEC. e OSC-3/NOISE como no dossiê §1/§7.5. Nenhuma escala foi
movida — só o desenho dos símbolos.

## Pendências honestas (para agente 2 e juízes)

- **Agente 2 (switches/rodas)**: intocado aqui — rockers planos, rodas
  ainda pílula estreita, jacks de footswitch GLIDE/DECAY por desenhar,
  emenda do MONO cruzando o texto (herdado do agente 3).
- A saia do seletor lê cônica e facetada a 300%, mas o facetamento é
  sutil de propósito (dossiê §1.1); se os juízes quiserem as facetas
  largas mais marcadas da foto de referência, é subir `modAmp` de 0,028
  para ~0,04 em `drawSkirt` do seletor — um número, sem redesenho.
- O cone das tampas tem ápice visível no centro (é assim no alumínio
  torneado real e na foto), mas em tampas pequenas (seletor, Ø17 px) o
  setor claro lê um pouco "fatia de pizza" a 300% com NEAREST; a 100% e
  em renderização normal lê como metal. Se incomodar, suavizar o expoente
  do lobo claro (1,5 → 1,2) ao custo de menos contraste de cone.
- Símbolos de waveform a 10×7 px são o limite de legibilidade da
  serigrafia nesse tamanho de painel; estão limpos e consistentes, mas
  tri-serra × serra continuam parecidos a 100% (também são no original).
