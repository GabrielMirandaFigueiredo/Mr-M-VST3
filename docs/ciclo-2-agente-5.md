# Ciclo 2 — Agente 5 (pesquisa visual): correções ao dossiê

Tarefa: corrigir/complementar `docs/referencias-visuais.md` onde os juízes
(agentes 8/9/10) apontaram erro ou falta de evidência. Nenhum código editado.
Método: medição pixel a pixel (PIL) na frontal `image-86e6b306.png`
(instrumento x≈42–922, y≈10–527), crops 3–4× (rodas, plaqueta, faixa de
madeira), foto vintage `image-fc2a4c7f.png` (painel esquerdo/jacks) e
screenshot do ciclo 1. Correções aplicadas no dossiê: §2.3 e §3.4 corrigidos
no lugar + nova §7 (revisão ciclo 2) com todos os alvos numéricos.

## Correções e alvos principais

1. **Rodas (§7.1)** — o erro era meu: §2.3 dizia largura ≈1/4 do painel
   esquerdo. Medido: face clara 8–9 px ≈ **9% do painel**; fenda ≈13% (o
   "~13%" do juiz 2 é a fenda, não a face). Alvo: painel esquerdo 148 px,
   **face da roda 13–15 px** (ciclo 1: 32–44), fenda 19–20 × 116–120 px,
   centros a +58/+119 px. Forma de cilindro que some nas extremidades da
   fenda (gradientes horizontal e vertical, passo das estrias comprimindo
   nas pontas), estrias passo 4 px com ΔL 8–14 (metade do contraste do
   ciclo 1), ponto Ø 4–5 px. **GLIDE/DECAY empilhados** à direita
   (rockers brancos 50–55 × 16–18 px) + **jacks de footswitch à esquerda**
   (anel Ø 19–22 px), rótulo entre jack e rocker — layout confirmado no
   crop vintage.
2. **Proporções (§7.2)** — foto medida: testeira 7,7% · painel **39,7%** ·
   faixa 17,4% · teclado 32,3% · base 2,9%. Alvo viável 1280×760:
   **48 / 312 / 124 / 244 / 32 px** (6,3 / **41,1** / 16,3 / 32,1 / 4,2%),
   todos os desvios ≤1,4 pp da foto. 40% exato (304 px) inviabiliza o
   respiro mínimo no OSC BANK (passo de fileira 91 px = envelope sem folga);
   312 px dá passo de 95 px com ~4 px de folga. Condição: knobs encolhem
   ~15% (FREQUENCY Ø 50–52, seletor 45–47, contínuo 39–41, razões do §1.4).
   **Colunas corrigidas** (divisórias medidas): CONTROLLERS 13,8% (169 px) ·
   OSC BANK 22,1% (271) · MIXER 25,9% (318) · MODIFIERS **22,1%** (271, não
   25%) · OUTPUT **12,2%** (150, não 10%) · POWER 3,9% (48).
   OUTPUT+POWER = 16,1%: é a largura que resolve as colisões do OUTPUT.
   Fileira do teclado: cheek 26 + painel das rodas 148 + teclas 1080 +
   cheek 26; passo da branca 41,5 px.
3. **Logo/plaqueta (§7.3)** — plaqueta medida 91×44 px (2,07:1), 49% da
   altura da faixa, margem direita ≈1,5 tecla. Alvo: **128×60 px** em faixa
   de 124 px, margem direita 58–64 px. Logo desenhado vetorialmente (não
   fonte): receita JUCE com caixa unitária 100×40, traço monoline de 5
   (18–20% da altura-x), "m" de um traço com dois arcos, **"oo" = dois anéis
   raio 11 com centros a 18 (sobreposição de 4 — o cruzamento é a
   assinatura)**, "g" com cauda descendente de laço aberto. "MUSIC INC."
   branco a 85% (não cinza apagado), "minimoog" bold altura-x ~11 px.
4. **Madeira/teclas/desgaste (§7.4)** — anti-laminado: poros 1–2 px
   (ΔL −8…−16), bandas irregulares 3–14 px (ΔL ±6–12, ondulação ±2–4 px),
   2–4 linhas de veio descontínuas (ΔL −14…−22), variação de matiz ±5%,
   **nenhum período regular mensurável**; veio horizontal em
   faixa/testeira/base, **vertical nas cheeks**. Teclas pretas: medido topo
   plano 35% do passo, silhueta com chanfros 49% — o "55–60%" só vale com
   chanfro+sombra. Alvo: **silhueta 21–23 px (52–56%), topo 16–17 px,
   chanfros 2,5–3 px/lado**; sólido de 55–60% ficaria mais largo que a foto
   (juízes: medir silhueta com chanfros). Lábio frontal da branca 4–6 px,
   fio de luz da preta ΔL +18–28. Desgaste: critério ΔL ≥6–8/255 a 300% em
   **todos** os materiais, teto ΔL 25/255 a 100%; intensidades revisadas
   (arcos no painel alfa 10–18%, oleosidade 6–10%, marquinhas da madeira
   16–26%, teclas 3–6% de variação, tampas com cone variando por knob);
   plástico mantém o nível do ciclo 1.
5. **Serigrafia (§7.5)** — título 16–17 px, subtítulo 12–13, rótulo 9,
   numeral 8, "ON" 7,5–8 (razão 1 : 0,55 : 0,47); respiros mínimos:
   texto×texto ≥4 px, texto×divisória ≥6 px, símbolo de WAVEFORM ≥6 px do
   título, numeral do topo ≥5 px do rótulo, envelopes vizinhos ≥6 px.
   Rockers uniformes 44–46 × 15–17 px; piloto Ø 11–12 sem halo; PHONES
   Ø 22–24.

## Ressalvas honestas

- A frontal de referência é um reissue em vista quase ortogonal; proporções
  são da projeção frontal (o painel real é inclinado). Para o plugin
  frontal, é a projeção que os juízes comparam — correto usar ela.
- Largura da tecla preta: há tensão entre o alvo herdado (55–60%) e a foto
  (silhueta 49%, topo 35%). Registrei o alvo de silhueta 52–56% com chanfro
  como compromisso e o critério de medição explícito para os juízes.
- Tamanhos de jack/rocker GLIDE-DECAY e do logo têm margem ±10% (foto
  vintage em perspectiva; plaqueta pequena na frontal).
