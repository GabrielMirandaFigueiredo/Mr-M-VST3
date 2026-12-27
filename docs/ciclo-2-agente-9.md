# Ciclo 2 — Agente 9 (JUIZ 2, rigidez +100%)

## VEREDITO: REPROVADO ❌ (muito perto; não idêntico no critério dobrado)

O ciclo 2 corrigiu quase todos os P0 do ciclo 1: proporções e colunas estão
no alvo do dossiê §7, as rodas viraram tiras estreitas em fenda, GLIDE/DECAY
empilharam com jacks, as colisões de serigrafia sumiram, `skin`/`lfoRate`
saíram da automação, há entrada externa real e o OVERLOAD responde ao drive
externo. Reprova no critério dobrado porque restam divergências perceptíveis
a 100% ou convincentes a 200–300% que um conhecedor aponta: **o logo da
plaqueta lê "maog"** (o "oo" interligado não se forma e "MUSIC INC." está
cinza com risco atravessando), **as linhas do MIXER das fileiras
EXTERNAL/NOISE flutuam à esquerda do switch** (no original ligam o switch ao
knob à direita), **os dois knobs VOLUME do OUTPUT são o mesmo parâmetro** e
**o A-440 ignora POWER/MAIN OUTPUT**, além de madeira com poros em
"tracinhos salpicados" a 300%, rockers ainda retângulos de UI com contorno
preto duro e teclas pretas largas/chapadas.

Método independente (sem ler vereditos de outros juízes deste ciclo):
screenshot `painel-ciclo2-teste.png` (1280×760, md5 `b36ecb21…`, idêntico ao
do agente 2 — determinismo confirmado) a 100% + crops 300% PIL/NEAREST em
`/tmp/j9c2/` (OSC, MIXER, MODIFIERS/OUTPUT, CONTROLLERS, rodas, plaqueta 3×
e 4×, madeira, teclas) e crops 4× da frontal `image-86e6b306.png` (plaqueta,
rodas, mixer); referências `image-fc2a4c7f.png`, `image-e8eb9da5.png`,
`image-f0151095.png` (alvo vintage, sem LFO RATE/rockers pretos do reissue);
dossiês visual (§7) e sonoro; registros dos agentes 1, 2, 3, 4, 5, 7 do ciclo
2; vereditos do ciclo 1 (agentes 8/9/10) conferidos item a item abaixo.
Medições próprias em px e medianas de cor (PIL). Som: `./build/engine_test`
rodado por mim (**63/63 ok**, exit 0) + demos 01–06 medidas. **Limite
honesto: sem audição humana** — som julgado por especificação do dossiê,
comportamento paramétrico e medição; timbre (caráter do ladder/saturação)
não foi ouvido. Nenhum código editado; sem repo/push.

## Tabela item × evidência × ok/divergência

### (a) Proporções / colunas — OK
| Item | Evidência medida | Alvo §7.2/foto | Julgamento |
|---|---|---|---|
| Alturas | testeira 48 (6,3%) · painel 312 (41,1%) · faixa 124 (16,3%) · teclado+rodas 244 (32,1%) · base 32 (4,2%) | foto 7,7/39,7/17,4/32,3/2,9% | ✅ desvios ≤1,4 pp (ciclo 1: painel +10 pp) |
| Colunas (útil 1227 px, divisórias x=195/466/784/1055/1205 medidas) | 169/271/318/271/150/48 px = 13,8/22,1/25,9/22,1/12,2/3,9% | idem §7.2 | ✅ exato |
| Fileira teclado | cheek 26 + painel rodas 148 (11,6%) + teclas 1080 (84,4%) + cheek 26; passo branca 41,5 px | §7.2 | ✅ |
| Janela | 1280×760 = 1,684:1 | ~1,67:1 | ✅ |

Ressalva menor: passo de fileiras 88/102 px não uniforme (declarado) — não
perceptível como erro de identidade a 100%.

### (b) Knobs + escalas — OK com divergência menor
- Tamanhos (código `kFreq=51, kSel=46, kCont=40`; razões 1 / 0,90 / 0,78) e
  tampas 64/37/58% conferem com §1.4 no crop 300%: contraste
  seletor (saia preta dominante, braço ponteiro fino até a borda, linha na
  tampa) × FREQUENCY (disco prata dominante, anel preto fino, ponto branco)
  × contínuo Cosmo (ponto branco alongado) está presente. Fim do "vinil" e da
  "engrenagem": saia cônica facetada sutil, silhueta quase circular, cone de
  alumínio variando por knob (sem clones idênticos).
- Escalas corretas no conteúdo (LO/32'…2', símbolos, −7…+7 ímpares, 0–10
  pares, CUTOFF −4…+4, M-SEC./SEC., OSC-3/NOISE), sem leituras digitais.
- **Zero colisões**: título WAVEFORM y=64–69 × símbolos y=80–90 (folga
  ~10 px) nos 3 osc; "5" do ATTACK (x≈899–906) × "200" do DECAY
  (x≈912–923) com folga de ~5 px nas duas fileiras — denso, mas sem leitura
  "5200"; "0" de TUNE/CUTOFF livres dos rótulos; "ON" do MAIN OUTPUT longe
  da divisória do POWER.
- ⚠️ Tampas leem **cinza escuro** a 100% contra o prata claro das fotos
  (crop OSC × frontal: na foto a tampa é o elemento mais claro do painel;
  aqui o cone fica em cinza médio). ⚠️ Símbolos de WAVEFORM à direita
  (pulsos) leem borrados/ambíguos a 100% — em parte é o tamanho, mas o
  tri-serra × serra e os pulsos quase se confundem. Não reprova sozinho;
  somado ao resto, é acabamento abaixo do "idêntico".

### (c) Switches / rodas / power / phones / LEDs / modo — DIVERGÊNCIA
| Item | Evidência | Julgamento |
|---|---|---|
| Código de cores/orientações | laranja 5 (OSC.3 vertical), azul 9 (WHITE/PINK vertical), branco GLIDE/DECAY empilhados + jacks, POWER preto vertical; sem ponto; sem LFO/rockers pretos do reissue | ✅ |
| Tamanhos | rockers uniformes 45×16 (azul medido 45×16), verticais 16×45, GLIDE/DECAY 52×17, jacks Ø21, piloto aro Ø11,5 (núcleo vermelho 7×7 px medido), PHONES Ø23 | ✅ §7.5 |
| Rodas | face clara **14 px** (x=77–90 / 138–151 medidos) = 9,5% do painel de 148; fenda ~19×118; altura clara ~109 px; centros +58/+119; ponto Ø4,5 (pitch centro, mod embaixo); centro `#E5E0D2`, laterais `#B0A997/#ADA693` | ✅ proporção §7.1 (ciclo 1: 32–44 px); ⚠️ centro um pouco abaixo da faixa `#E9E6DC–#F0EDE4` e estrias a 300% ainda mostram grade regular tipo xadrez fino |
| Forma do rocker a 300% | retângulos de cantos arredondados com **contorno preto duro** e gradiente chapado; emenda central é linha fina, degrau/inclinação mal se lê; metade afundada só escurece | ❌ plástico rocker ainda lê UI, não peça inclinada em recesso (crops MIXER/CONTROLLERS × frontal) |
| Cores amostradas | azul metade saliente `#92B9C1` (faixa `#7FA3B0–#93BEC9` ✅), afundada `#729295`; **laranja saliente `#D86735`, afundada `#B45429`** | ⚠️/❌ laranja escuro/amarronzado vs alvo vintage `#E85A1E–#F07020` — a 100% os laranjas leem "ferrugem", não o vermelho-laranja das fotos |
| Linhas do MIXER | fileiras OSC1/2/3 ligam VOLUME→switch ✅; **fileiras EXTERNAL/NOISE têm a linha à esquerda do switch, flutuando sem ligar a nada** | ❌ no original (crop 4× da frontal) a linha sai à **direita** do switch até o knob EXTERNAL/NOISE VOLUME. Erro de serigrafia visível a 100% |
| Rótulos keyboard control | "KEYBOARD CONTROL 1" sobre o 1º rocker e só "2" sobre o 2º | ⚠️ original: "1" e "2" à esquerda dos rockers com "KEYBOARD CONTROL" entre eles (frontal). Legível, mas não é o layout |
| Respiros | OSC.3 CONTROL ~3 px da divisória e FILTER MODULATION ~5 px (declarado agente 3) | ⚠️ abaixo dos ≥6 px do §7.5, sem colisão |
| OVERLOAD/PHONES/piloto | lente escura com aro à direita do EXTERNAL, PHONES com aro fino, piloto pequeno sem halo | ✅ visual; comportamento em (g) |
| MONO/POLY/UNISON | única adição, sem emenda cruzando texto, fonte na escala da serigrafia | ⚠️ permitido, mas ainda lê botão de UI arredondado com fio de luz na base, não plástico do painel; botões grandes vs. rockers vizinhos |

### (d) Madeira / painel / plaqueta — DIVERGÊNCIA
| Item | Evidência | Julgamento |
|---|---|---|
| Cor madeira | faixa mediana `#AD6F38`, testeira `#AF7138`, base `#A36733` | ✅ faixa `#A96A34–#C07030` |
| Veio/material | bandas horizontais irregulares + poros; cheeks com veio vertical | ⚠️ a 100% ainda laranja uniforme demais vs nogueira das fotos; a 300% os poros leem **tracinhos escuros salpicados em grade aleatória** (crop madeira/plaqueta) — textura desenhada, não poro de madeira. Melhor que o laminado do ciclo 1, abaixo de convincente no critério dobrado |
| Painel | mediana `#35383B`–`#3E4144` no topo, grafite micropontilhado, sem escovado; divisórias finas uniformes (fim da régua bege) | ✅ |
| Plaqueta geometria | **128×60 px (2,13:1)** medido (x=1066–1193, y=392–451), 48% da faixa, margem direita 61 px, centrada | ✅ §7.3 |
| Logo "moog" | crop 4×: lê **"maog"** — o primeiro "o" perde o arco esquerdo ao fundir com o "m"/segundo "o", não se forma o cruzamento em infinito do logo real (crop 4× da frontal); traço alto/grosso demais vs. logo | ❌ perceptível a 100% para quem conhece; é o elemento mais olhado da faixa |
| "MUSIC INC." | cinza apagado com um risco horizontal atravessando a linha | ❌ §7.3 pede branco a ~85%; o risco lê defeito, não desgaste |

### (e) Teclas — DIVERGÊNCIA (menor)
44 teclas (26/18), sem rótulos, sem feltro vermelho. Brancas mediana
`#E0DDD2–#E9E6DE` por tecla (branco quente com variação, ✅), lábio frontal
presente. Pretas: silhueta medida **24 px = 57,8% do passo** (alvo §7.4:
21–23 px, 52–56%), topo plano 14 px (33,7%, foto ~35% ✅), comprimento
150 px / 232 px da branca visível = **64,7%** (alvo 60–63%). A 300% as pretas
são retângulos chapados com banda frontal preta e risquinhos verticais
desenhados; chanfro lateral mal se lê. Uma branca amarelada se destaca como
grupo à direita a 100% (declarado pelo agente 3, confirmado). Melhor que os
44% do ciclo 1; ainda não "tecla acetinada" no critério dobrado.

### (f) Desgaste — OK com ressalva
Invisível a 100% (nenhum arranhão chama atenção antes dos controles ✅),
perceptível a 300% nos quatro materiais (micro-riscos em arco e oleosidade
no painel, marquinhas de borda na madeira, variação/amarelamento e
microfissuras nas teclas, polimento/desbotamento nos rockers, tarnish nos
aros), determinístico (md5 idêntico entre screenshots), sem sujeira
exagerada e com coerência de uso. Ressalvas: parte do desgaste ainda lê
"desenhado" a 300% (poros-tracinho da madeira, risquinhos verticais nas
teclas pretas, risco atravessando o "MUSIC INC.") e o amarelamento de
teclas aparece como mancha de grupo a 100% à direita. Equilíbrio entre
materiais muito melhor que no ciclo 1.

### (g) Som / parâmetros / automação / entrada externa — OK com divergências funcionais
`./build/engine_test` rodado por mim: **63/63 ok**. Evidências: afinação
110,0000 Hz; auto-oscilação canta a 1000 Hz com emphasis 1 (RMS 0,169), já
canta em 0,85, não canta em 0,65; graves caem com emphasis (razão 0,62);
mod wheel 0 = 110 Hz exatos, wheel máx. ~18 st pico a pico (média 131,7 Hz —
corrigido o dobro do ciclo 1); low-note priority; pitch bend ±7 st; osc3
control off 5,83–350 Hz ignorando teclado, LO livre centro 2,73 Hz;
envelopes tau, release DECAY off 15 ms; glide log; reverse saw osc3;
pulsos 29%/15%; sem reset de fase; mixer comprime (1,49×); contour 6,31
oitavas (calibração do service manual); **entrada externa real** (audível
RMS 0,183 a 220 Hz, gated sem nota, switch off não entra, volume razão 5,0,
feedback despluga); **OVERLOAD pelo drive externo** (acende 1,75, apagada
0,35, responde com switch off, saída alta sozinha = 0,00, feedback forte
1,06). Demos 01–06: 48 kHz estéreo, pico 0,891 em todas, RMS
0,148/0,245/0,256/0,181/0,172/0,182, nenhuma silenciosa/clipada.
Automação: sem `skin`/`lfoRate` (grep só acha comentários da remoção;
parâmetros extras só `drift/legato/velocity/unisonDetune` com defaults
fiéis). Barramento de entrada estéreo/mono/desativado aceito.

Divergências que reprovam no critério dobrado:
- ❌ **Os dois knobs VOLUME do OUTPUT compartilham o parâmetro `volume`**
  (`PluginEditor.cpp:1435/1438`): girar o VOLUME do PHONES gira o principal
  e vice-versa. No original são dois atenuadores independentes; o
  comportamento é visível/audível em uso normal.
- ❌ **A-440 ignora POWER e MAIN OUTPUT**: o seno é somado depois do motor
  (`PluginProcessor.cpp:226`) sem passar por `power/mainOn/volume` — com o
  instrumento "desligado" o tom continua soando no nível fixo.
- ⚠️ Residuais documentados (não reprovam sozinhos, são incerteza de fonte):
  LO −48 vs −60 st, pulso largo 29 vs 35%, referência do keyboard control,
  amplitudes por forma de onda, tapers de knob, glide RC-log vs taxa
  proporcional 1 ms–1 s/oitava da spec (parâmetro vai a 10 s de tau).
  `outputLevel` legado no processor é cosmético (editor já lê
  `overloadLevel > 1.0`).

### (h) Adições proibidas / faltas — OK
Painel sem presets, folha de patch, skin, leituras digitais, LFO RATE ou
rockers pretos do reissue; única adição visível = MONO/POLY/UNISON em
CONTROLLERS (permitida). Automação sem `skin`/`lfoRate` — a violação do
ciclo 1 foi removida de verdade. Faltas do ciclo 1 sanadas: jacks de
footswitch GLIDE/DECAY desenhados, entrada externa real, logo desenhado
(embora com o defeito de leitura do item d). Nada proibido restante.

## Conferência item a item dos vereditos do ciclo 1
| Item ciclo 1 (juízes 8/9/10) | Ciclo 2 |
|---|---|
| Rodas-pá 32–44 px, pílula nervurada | ✅ face 14 px em fenda, cilindro que some nas pontas |
| Painel 50% / teclado 26,8% / colunas OSC +3,3 pp, OUTPUT −1,3 pp | ✅ 41,1% / 32,1% / colunas exatas §7.2 |
| Colisões WAVEFORM×título, "5200", TUNE/CUTOFF "0", OSC.3×divisória, ON×POWER, PHONES×escala | ✅ zero colisões medidas |
| Madeira laminada laranja, veio invisível | ⚠️ melhor (bandas/poros/cheeks verticais), ainda salpicada a 300% e laranja a 100% |
| Logo fonte genérica, plaqueta grande | ⚠️ geometria certa e desenho vetorial, mas lê "maog" e MUSIC INC. cinza |
| Knobs vinil/engrenagem/tampas-clone, ponteiro some | ✅ saia cônica, flautas rasas, cone variando por knob, ponteiro até a borda |
| Rockers planos, contorno duro, tamanhos inconsistentes, piloto/PHONES cartoon | ⚠️ tamanhos uniformes e piloto/PHONES certos; forma ainda UI com contorno duro |
| GLIDE/DECAY lado a lado, sem jacks | ✅ empilhados + jacks Ø21 |
| Linhas MIXER flutuando (OSC2/3) | ⚠️ OSC ligadas; EXTERNAL/NOISE agora flutuam do lado errado |
| Divisória MODIFIERS régua bege | ✅ fina como as verticais |
| Teclas pretas 44% sólidas, sem chanfro | ⚠️ silhueta 57,8% (alvo 52–56%), topo 33,7%, forma ainda chapada |
| Desgaste abaixo do limiar em madeira/metal/marfim | ✅ perceptível a 300% nos 4 materiais, invisível a 100%, determinístico |
| `skin`/`lfoRate` na automação | ✅ removidos (estado antigo limpo) |
| Sem entrada externa; OVERLOAD por saída | ✅ entrada real + feedback normalizado; OVERLOAD pelo drive externo |
| Modulação ±18 st/±2 oit (dobro), contour 4 oit, base osc3 arbitrária | ✅ ~18 st pico a pico, contour 6,3, base ancorada no LO livre |
| MONO/POLY/UNISON botões UI com emenda no texto | ⚠️ emenda fora do texto; ainda lê botão de UI |
| Dossiê §2.3 roda "1/4 do painel" | ✅ corrigido §7.1 (face ~9%, fenda ~13%) |

## Lista priorizada acionável (para o próximo ciclo)
1. **[Agente 3/2] Logo da plaqueta**: redesenhar o "oo" para ler "moog" a
   100% e a 400% (cruzamento em infinito visível, primeiro "o" fechado, sem
   fundir com o "m"); "MUSIC INC." em branco ~85% e sem risco atravessando.
2. **[Agente 4/editor] VOLUME independentes + A-440 no caminho certo**:
   parâmetro próprio para o VOLUME do PHONES (migração de estado sem
   quebrar) e A-440 passando por POWER/MAIN OUTPUT (e idealmente pelo
   volume), como no instrumento.
3. **[Agente 3] Linhas do MIXER**: fileiras EXTERNAL/NOISE com a linha à
   direita do switch ligando ao knob; de quebra, rótulos KEYBOARD CONTROL
   no layout original ("1"/"2" à esquerda, título entre os rockers).
4. **[Agente 2] Rockers como plástico**: tirar o contorno preto duro,
   degrau/inclinação legível a 300% (sombra da metade saliente sobre a
   afundada), laranja para a faixa `#E85A1E–#F07020`; MONO/POLY/UNISON no
   mesmo plástico e escala dos rockers vizinhos.
5. **[Agente 3] Madeira**: poros menos "tracinho salpicado" (mais finos,
   agrupados ao longo do veio, ΔL menor) e base um pouco menos laranja sem
   sair da faixa; teclas pretas para silhueta 21–23 px e comprimento
   60–63% com chanfro legível; reduzir a mancha de amarelamento à direita.
6. **[Agente 1] Tampas mais claras** (prata próximo ao das fotos sem
   estourar) e símbolos de pulso/tri-serra mais legíveis a 100%.

## O que está no nível (não regredir)
Proporções/colunas exatas do §7.2; rodas estreitas em fenda com
GLIDE/DECAY empilhados e jacks; zero colisões de serigrafia; os 3 tipos de
knob com escalas fiéis e tampas não-clonadas; código de cores e orientações
vintage sem nada do reissue; desgaste equilibrado, determinístico e no
limiar certo; automação limpa sem skin/LFO; e o motor: modulação pela fonte
real na profundidade certa, filtro que auto-oscila e perde graves, contour
de 6,3 oitavas, entrada externa real com feedback normalizado e OVERLOAD
pelo drive externo — 63/63 testes e demos sãs, tudo por medição.
