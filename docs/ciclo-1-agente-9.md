# Ciclo 1 — Agente 9 (Juiz 2, rigidez +100%)

## VEREDITO: REPROVADO ❌

Reconhecível como Minimoog e muito melhor que a v0.5, mas **não** passa no
critério dobrado: há divergências gritantes a 100% (rodas-pá, painel alto
demais, madeira laminada laranja, colisões de serigrafia), desgaste
praticamente invisível mesmo a 300% e uma adição proibida na automação
(`skin`). Som: aprovado por especificação/medição (limite declarado abaixo).

Método: screenshot `painel-ciclo1-teste.png` (1280×760, md5 `f0abc4a0…`,
idêntico ao do agente 3) lido a 100% + crops 300% (PIL/NEAREST em
`/tmp/j9-*.png`: knobs OSC, MIXER, MODIFIERS/OUTPUT, CONTROLLERS,
rodas/teclas, madeira/plaqueta) comparados às referências
`image-86e6b306.png` (reissue frontal, 959×540; crop das rodas 4×),
`image-fc2a4c7f.png` (vintage), dossiês visual/sonoro e registros dos
agentes 1, 2, 3, 4, 7. Cores por mediana de pixels (PIL). Som:
`./build/engine_test` rodado por mim (48/48 ok, exit 0) + medição das
demos com `wave`/RMS. **Sem audição humana** — som julgado só por
especificação e medição.

## Tabela item × evidência × julgamento

### (a) Proporções / colunas — DIVERGÊNCIA
| Item | Evidência medida | Alvo (dossiê §3.4/foto) | Julgamento |
|---|---|---|---|
| Painel de knobs | 380/760 px = **50,0%** da altura | ~40% | ❌ +10 pp (tolerância dobrada: poucos pp) |
| Faixa de madeira | 114 px = 15,0% | ~15% | ✅ |
| Teclado+rodas | 204 px = 26,8% | ~30% | ❌ −3,2 pp |
| Testeira | 34 px = 4,5% | ~6% | ⚠️ −1,5 pp |
| Colunas (larg. útil ~1224 px) | CONTROLLERS ~14,9% · OSC BANK ~25,3% · MIXER ~24,5% · MODIFIERS ~23,3% · OUTPUT ~8,7% · POWER ~3,3% | 14 · 22 · 25 · 25 · 10 · 4% | ❌ OSC +3,3 pp, OUTPUT −1,3 pp |
| Rodas | **44 px de largura = ~26% do painel das rodas** (172 px), 104 px alt. | foto: ~14/110 px = **~13%** da largura do painel; alt. ~49% | ❌❌ largura **2×** a real — lê como pá/remada, não roda Minimoog. Nota: o dossiê §2.3 diz "≈1/4 da largura", o que contradiz a própria foto de referência; corrigir o dossiê (agente 5) |

### (b) Knobs + escalas — DIVERGÊNCIA
| Item | Evidência | Julgamento |
|---|---|---|
| Diâmetros relativos | FREQUENCY 60 > seletor 54 (0,90) > contínuo 47 (0,78) px | ✅ razões do §1.4 |
| Tampa/diâmetro | 64% / 37% / 58% declarados e coerentes no crop 300% | ✅ |
| Material a 300% | tampas = disco prata **chapado** com cone pintado; seletor com anéis concêntricos tipo "disco de vinil"; contínuo/FREQUENCY com anel em **engrenagem** de dentes marcados | ❌ baquelite/alumínio escovado não convincente a 300% (§1: facetas/ondulação sutis, silhueta quase circular) |
| Ponteiro do seletor | fio fino que some na metade da saia; posição lê-se mal a 100% | ⚠️ braço deveria ir até a borda, legível |
| Colisões de escala | símbolos de WAVEFORM **sobre** o título "WAVEFORM" nos 3 osc; "0" do TUNE encostado no título; "5" do ATTACK + "200" do DECAY leem **"5200"** (idem LOUDNESS); "8" do AMOUNT OF CONTOUR encosta no divisor e no "0" do VOLUME; "2"/"8" do VOLUME/PHONES cortados pelo divisor/jack; "ON" do MAIN OUTPUT atravessado pela linha da faixa POWER | ❌❌ critério dobrado: zero colisões/leituras erradas |

### (c) Switches / rodas / power / phones / LEDs — DIVERGÊNCIA
| Item | Evidência | Julgamento |
|---|---|---|
| Código de cores/orientações | laranja=modulação (5, OSC.3 vertical), azul=áudio (9, WHITE/PINK vertical), branco GLIDE/DECAY, POWER preto vertical c/ piloto; sem LFO RATE/rockers pretos do reissue | ✅ |
| Forma a 300% | retângulos **planos** com contorno preto duro de UI; emenda central é só uma linha, sem degrau/inclinação convincente; tamanhos inconsistentes (52×22 MIXER vs 46×21 MODIFIERS vs 40×20 MAIN OUTPUT) | ❌ plástico rocker não convincente |
| Cor azul | mediana `#86A3AC` (crop MIXER) | ⚠️ dentro da faixa do dossiê, mas bem mais pálida/cinza que o azul-ciano das fotos |
| GLIDE/DECAY | lado a lado acima das rodas | ❌ original: empilhados (vintage com jacks de footswitch); declarado pelos agentes 2/3, segue divergência |
| Piloto POWER / PHONES | piloto = bola vermelha brilhante grande com glow; jack PHONES Ø~29 px cartoon com aro grosso | ❌ original: lente pequena (~0,35× knob), aro fino |
| OVERLOAD | posição certa (direita do EXTERNAL), lente escura | ✅ visual; ❌ comportamento: reflete nível de saída, não drive do external input (declarado agente 4) |

### (d) Madeira / painel / plaqueta — DIVERGÊNCIA
| Item | Evidência | Julgamento |
|---|---|---|
| Cor da madeira | faixa mediana `#AD6F37`, testeira `#C17D3F` | ✅ dentro de `#A96A34–#C07030` |
| Veio/material a 100–300% | superfície **laranja uniforme tipo laminado/MDF**, veio quase invisível mesmo a 300%, sem poros/bandas; a 100% é a maior diferença de "temperatura" vs. nogueira das fotos | ❌❌ |
| Painel | mediana `#3C3E41`, grafite sem escovado | ✅ cor; ⚠️ textura micropontilhada invisível, lê como cinza chapado de UI |
| Plaqueta | 141×64 = 2,2:1, 3 linhas, posição/margem certas | ✅ proporção; ❌ "moog" é fonte genérica sem o "oo" interligado, "MUSIC INC." cinza apagado — a 300% não é o logo |

### (e) Teclas — DIVERGÊNCIA (menor)
Brancas mediana `#E7E4DC` ✅, sem rótulos nem feltro vermelho ✅, 44 teclas ✅.
Pretas 62% do comprimento / 58% da largura ✅ (§3.3). Porém a 300%: brancas
com degradê cinza no topo e sem lábio frontal, pretas chapadas com faixa
brilhante no topo — plástico de UI, não tecla acetinada com chanfro. ⚠️/❌
no critério de material a 300%.

### (f) Desgaste — DIVERGÊNCIA
Nos crops 300% (knobs, switches, rodas, madeira, plaqueta, teclas) o
conjunto lê **limpo/sintético**: madeira sem marquinhas de borda visíveis,
teclas uniformes sem variação perceptível, painel sem micro-riscos em arco
perceptíveis, switches com no máximo 1–2 risquinhos fantasmas. O critério
dobrado exige desgaste sutil **perceptível a 200–300%** em plástico,
madeira, metal e marfim — aqui está abaixo do limiar de percepção (as
intensidades alfa declaradas são baixas demais no resultado final).
Determinismo ✅ (md5 idêntico entre screenshots). Sem sujeira exagerada ✅.

### (g) Som / parâmetros — APROVADO por especificação/medição
`./build/engine_test`: **48/48 ok**. Evidências: auto-oscilação canta a
1000 Hz com cutoff 1000 (RMS 0,169), já canta em emphasis 0,85 (0,113) e
não em 0,65 (~0) — início ~78% como o dossiê; graves caem com emphasis
(razão RMS 0,62); mod wheel 0 = 110,0000 Hz exatos (sem modulação), wheel
máx. desvio enorme (159 Hz médios, ±18 st); low-note priority (grave
segura 111,4 Hz, aguda assume 220 ao soltar); pitch bend ±7 st
(164,3/74,3 Hz); osc3 control off 6,67–440 Hz ignorando teclado; envelope
tau (36,8% em 1 tau; release DECAY off 15 ms → 5,0% em 45 ms); glide log
(187,5 Hz em 1 tau); reverse saw osc3; pulsos 29%/15%; mixer comprime
(3 osc = 1,49× RMS); feedback external estável (pico 0,337); LO −48 st.
Demos 01–06: 48 kHz estéreo, pico 0,891 (−1 dB) em todas, RMS
0,148/0,245/0,256/0,181/0,172/0,182, nenhuma silenciosa/clipada.
Ressalvas (não reprovam sozinhas, são incertezas documentadas do dossiê):
LO −48 vs −60, pulso largo 29 vs 35%, contour 4 vs ~6,3 oitavas, base do
osc3 livre 55 Hz, taper quadrático da mod wheel. **Limite: ninguém ouviu;
timbre real (saturação, caráter do ladder) não foi julgado por audição.**

### (h) Adições proibidas / faltas — DIVERGÊNCIA
- ❌ **`skin` ("Skin: Realista/Cartoon") ainda existe na automação**
  (`PluginProcessor.cpp:97`) — regra explícita: sem skin *inclusive na
  automação*. Só isso já reprova no critério dobrado.
- ⚠️ `lfoRate` "LFO Rate (unused)" na automação (`:39`): original não tem
  LFO dedicado; parâmetro morto exposto ao usuário.
- ✅ Sem presets/folha de patch no painel; sem leituras digitais; única
  adição visível = MONO/POLY/UNISON — mas ❌ desenhada como botões de UI
  brilhantes com texto grande, não como rocker do painel.
- ✅ Sem LFO RATE/rockers pretos do reissue (alvo vintage respeitado).

## Lista priorizada acionável (por agente responsável)

1. **Agente 4 (motor/processor)**: remover `skin` e `lfoRate` da automação
   (ou justificar migração de estado sem expô-los); OVERLOAD deve refletir
   drive do external input, não saída.
2. **Agente 2 (switches/rodas)**: rodas com **metade da largura** (~22 px,
   ~13% do painel), estrias finas sem efeito "persiana"; GLIDE/DECAY
   empilhados (+ jacks vintage se couber); rockers com degrau/inclinação
   reais, sem contorno preto de UI, tamanhos uniformes; piloto POWER e
   PHONES menores/mais finos; MONO/POLY/UNISON como rocker do painel.
3. **Agente 3 (texturas/proporções)**: painel 50% → o mais perto de 40%
   possível (teclado → ~30%); madeira nogueira com veio/poros/bandas
   visíveis a 300% sem escurecer a base; logo "moog" desenhado (oo
   interligado); teclas com lábio/chanfro e sem degradê cinza.
4. **Agente 1 (knobs/escalas)**: eliminar **todas** as colisões listadas em
   (b) (WAVEFORM×símbolos, "5200", AMOUNT×divisor, PHONES×escala, TUNE×0);
   saia do seletor sem anéis de vinil, anel contínuo sem dentes de
   engrenagem, tampa com escovado radial convincente a 300%; ponteiro até
   a borda.
5. **Agentes 1+2+3 (desgaste)**: subir o desgaste até ser perceptível a
   300% e invisível a 100% (micro-riscos em arco, marquinhas de borda da
   madeira, variação entre teclas/rockers, oleosidade) — hoje está abaixo
   do limiar; manter determinismo.
6. **Agente 5 (dossiê)**: corrigir §2.3 — largura da roda ≈13% do painel
   das rodas na foto, não 1/4 (o erro do dossiê induziu as rodas-pá).

## O que está certo (não regredir)
Layout/ordem das 5 seções, código de cores e orientações dos rockers,
razões de knob/tampa, escalas serigrafadas corretas no conteúdo, plaqueta
2,2:1, cores amostradas dentro das faixas, ausência de presets/leituras
digitais/LFO do reissue, motor sonoro conforme dossiê nos itens
verificáveis (48/48 testes), desgaste determinístico sem exagero.
