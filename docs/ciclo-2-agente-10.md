# Ciclo 2 — Agente 10 (JUIZ 3, critério +200%, o mais rígido): veredito

## VEREDITO: REPROVADO ❌

Método independente (sem consultar vereditos de outros juízes deste ciclo):
screenshot `painel-ciclo2-teste.png` (1280×760, md5 `b36ecb21…`, idêntico ao
do agente 2) lido a 100% e em crops 300–400% PIL/NEAREST em `/tmp/j10c2/`
(OSC BANK, CONTROLLERS, MIXER, MODIFIERS, OUTPUT, rodas, plaqueta, teclas,
knobs isolados, madeira), com medição de pixels e cores medianas;
referências `image-86e6b306.png` (reissue frontal — alvo vintage, sem copiar
LFO RATE/rockers pretos), `image-e8eb9da5.png`, `image-f0151095.png`,
`image-fc2a4c7f.png` (vintage); dossiês visual (§7) e sonoro; registros dos
agentes 1, 2, 3, 4, 5 e 7 do ciclo 2; vereditos do ciclo 1 (agentes 8, 9,
10) conferidos item a item abaixo. Som: `./build/engine_test` rodado por
mim (**63/63 ok, exit 0**), demos 01–06 medidas, código de
parâmetros/automação/entrada externa/OVERLOAD/A-440/VOLUME conferido.
**Limite declarado: sem audição humana** — som julgado por
especificação/medição. Nenhum código editado; sem repo/push.

Resumo: o ciclo 2 corrigiu quase todos os P0 do ciclo 1 (proporções,
colunas, colisões, rodas, jacks, logo, teclas pretas, `skin`/`lfoRate`,
entrada externa, OVERLOAD). É um Minimoog convincente a 100%. Mas o critério
deste juiz é *idêntico* — qualquer divergência perceptível reprova — e
restam divergências perceptíveis a 100% (madeira laranja laminada, tampas
em cone "fatia de pizza", linhas flutuantes do MIXER, botões MODE de UI,
teclas pretas com contorno interno) e funcionais (A-440 ignora
POWER/MAIN OUTPUT/volume; os dois VOLUME do OUTPUT giram juntos). Não é
"idêntico"; é "muito próximo".

## Conferência das correções do ciclo 1 (juízes 8/9/10)

| Item ciclo 1 | Estado ciclo 2 (evidência minha) |
|---|---|
| Painel 50% / teclado 26,8% | ✅ 312/760 = 41,1% / 244 = 32,1% (transições medidas y=48/360/484/728) |
| Colunas OSC 25,3% / OUTPUT+POWER 11,6% | ✅ divisórias medidas x=195/466/784/1055/1205 → 13,8/22,1/25,9/22,1/12,2/3,9% |
| 8 colisões de serigrafia | ✅ sem sobreposição nos crops (WAVEFORM livre, sem "5200", ON livre); respiros abaixo do §7.5 restam (ver b) |
| Rodas-pá 32–44 px | ✅ face clara 14 px (x=77–90 e 138–151 a y=640), fenda ~19,5 px, somem nas pontas |
| GLIDE/DECAY lado a lado, sem jacks | ✅ empilhados + jacks Ø~21 px desenhados, ON visível |
| Teclas pretas 44% | ✅ silhueta 23–24 px a y=620–625 = 55–58% do passo 41,5; comprimento ~62% |
| Logo fonte genérica | ✅ vetorial, "oo" interligado com cruzamento visível no crop; plaqueta medida 128×59 px |
| `skin`/`lfoRate` na automação | ✅ grep em Source/tests/tools só acha comentários da remoção |
| Sem entrada externa | ✅ barramento estéreo "External Input" (`PluginProcessor.cpp:104`), mono/desativada aceitas; testes ext 7/7 |
| OVERLOAD por saída | ✅ `overloadLevel` do drive externo pré-switch; editor lê `> 1,0` (`PluginEditor.cpp:2061`); 5/5 testes |
| Rockers 3 tamanhos / planos | ⚠️ uniforme 45×16 (GLIDE/DECAY 52×17), degrau desenhado; material ainda sintético (ver c) |
| Linhas do MIXER flutuantes | ❌ **parcial**: linhas de OSC ligam; as de EXTERNAL/NOISE flutuam à esquerda sem ligar aos knobs da direita (crop MIXER) |
| Madeira laminada | ❌ melhorou (poros/bandas), mas ainda lê laminada laranja a 100% (ver d) |
| Tampas-clone / engrenagem / vinil | ⚠️ clones e dentes acabaram; cone "pizza" e saia-disco plana restam (ver b) |
| Desgaste desequilibrado | ⚠️ todos os materiais cruzam o limiar a 300%; equilíbrio e naturalidade ainda falham (ver f) |
| Emenda cruzando MONO | ✅ sem emenda no texto; forma de botão de UI resta (ver c) |
| Piloto/PHONES grandes | ⚠️ piloto vermelho Ø7 px medido (bbox 1225–1231×196–202) ok; PHONES ainda rosca cinza chapada (ver c) |
| Incertezas sonoras (9) | ⚠️ contour 6,3 oit., modulação pico-a-pico e base osc3 ancorados em fonte; LO/pulso/tapers/amplitudes/referência keyboard seguem abertos (ver g) |

## Tabela item × evidência × resultado

### (a) Proporções / colunas
| Item | Evidência medida | Resultado |
|---|---|---|
| Janela | 1280×760 = 1,684:1 | ✅ |
| Alturas | testeira 48 (6,3%), painel 312 (41,1%), faixa 124 (16,3%), teclado 244 (32,1%), base 32 (4,2%) | ⚠️ alvo §7.2 cumprido, mas vs. foto (7,7/39,7/17,4/32,3/2,9) desvios de até 1,4 pp — perceptível lado a lado; neste critério, divergência |
| Colunas | 13,8/22,1/25,9/22,1/12,2/3,9% (divisórias acima) | ✅ |
| Fileiras do painel | y=114/202/304, passo 88/102 px assimétrico (declarado agente 3) | ❌ fileira 3 "cai" 14 px; no original o passo é regular — perceptível comparando OSC-2×OSC-3 |
| Painel das rodas | 148 px (11,6%), teclas 1080 (84,4%), passo branca 41,5 px | ✅ |
| Cheeks | 26 px chapadas, sem chanfro/profundidade | ❌ no instrumento a cheek tem espessura e sombra lateral; aqui é tira laranja plana colada na borda |

### (b) Knobs + escalas
| Item | Evidência | Resultado |
|---|---|---|
| Tamanhos | FREQUENCY Ø51 > seletor Ø46 > contínuo Ø40; tampas 64/37/58% | ✅ razões §1.4 |
| Tampa de alumínio | cone angular com ápice pontual no centro e setor claro tipo "fatia de pizza" em **todos** os knobs (crops 300–400%); matiz azul-acinzentado frio | ❌ alumínio torneado real tem cone suave sem ápice marcado nem fatia; perceptível a 100% em FREQUENCY/CUTOFF. Variação por knob existe (medianas de caixa #717374/#726F6C/#6A6D6F) mas o desenho é o mesmo |
| Saia do seletor | disco preto quase plano, facetas invisíveis mesmo a 400%; ponteiro fino que some na saia escura | ❌ lê "disco de vinil fosco", não baquelite cônica facetada; posição lê mal a 100% |
| Saia do contínuo/FREQUENCY | silhueta quase circular, sem dentes | ✅ |
| Escalas (conteúdo) | LO/32'…2', símbolos, −7…+7 ímpares, 0–10 pares, CUTOFF −4…+4, M-SEC./SEC., OSC-3/NOISE | ✅ |
| Símbolos WAVEFORM | caixa 10×7 px, traço grosso; pulsos da direita leem "on"/pilha de retângulos a 300%, tri-serra × serra quase iguais a 100% | ❌ serigrafia original é fina e legível; aqui é pictograma chunky |
| Numerais RANGE | apóstrofos de 16'/8'/4'/2' destacados/flutuando do numeral (crop 400%) | ❌ perceptível a 200–300% |
| Respiros | sem colisão; mas "−5"×"200" em MODIFIERS justos nas 2 fileiras, OSC.3 CONTROL ~3 px da divisória e FILTER MODULATION ~5 px (declarado; §7.5 pede ≥6 px texto×divisória) | ❌ abaixo do próprio dossiê |
| Serigrafia (fonte) | sans genérica, rótulos/títulos grandes e espaçados vs. original arejado e pequeno | ❌ a 100% o painel lê "UI desenhada", não serigrafia vintage |

### (c) Switches / rodas / power / phones / LEDs / modo
| Item | Evidência | Resultado |
|---|---|---|
| Cores/orientações/estado | laranja 5 (OSC.3 vertical), azul 9 (WHITE/PINK vertical), branco GLIDE/DECAY, POWER preto vertical; estado inverte as metades (medido: MIXER linhas on L/R lum. ~140/177, off ~173/133) | ✅ semântica |
| Material do rocker | duas metades de tom chapado com ΔL ~35–40 entre elas (azul L #6C8B8E × R #8CB4BB; laranja #BF5A2F × #9D4720), contorno preto duro, emenda reta | ❌ lê botão bicolor de UI, não plástico inclinado acetinado; contraste entre metades forte demais |
| Linhas do MIXER | OSC1–3 ligam VOLUME→switch; EXTERNAL e NOISE têm linha à esquerda terminando no vazio, sem ligar ao knob da direita | ❌ divergência perceptível a 100%, herdada do ciclo 1 |
| Rodas | face 14 px, centro #E4E1D2, laterais #A49C88, ponto Ø~4,5 px (pitch centro, mod embaixo), somem nas pontas | ✅ forma geral |
| Estrias das rodas | passo 4 px perfeitamente regular, série do centro alternando 229/237 (ΔL≈8) em pares | ⚠️ a 300% NEAREST lê padrão impresso/persiana fina; original é irregular |
| Jacks GLIDE/DECAY | anel Ø21, furo escuro, porca hexagonal | ⚠️ presente; desenho cartoon (hexágono regular, aro grosso) a 300% |
| Parafusos do painel esquerdo | blobs cinza Ø~7 px; o inferior direito encosta no ponto de "MOD." | ❌ colisão menor + forma sintética |
| POWER/piloto | rocker preto vertical 16×45, ON embaixo; piloto Ø7 px vermelho saturado | ⚠️ tamanho ok; rocker chapado e piloto "LED moderno" brilhante vs. lente vintage |
| PHONES | aro Ø~23 px cinza claro chapado com furo preto | ❌ lê rosca/donut de UI, não jack metálico fino |
| OVERLOAD | lente escura/marrom à direita do EXTERNAL INPUT VOLUME, rótulo acima; comportamento corrigido (g) | ✅ |
| MONO/POLY/UNISON | única adição, sem emenda no texto | ❌ forma: botões retangulares glossy com fio de luz na base e texto grande — UI moderna, não plástico do painel; área de CONTROLLERS abaixo de MODULATION MIX fica vazia/morta vs. densidade do original |

### (d) Madeira / painel / plaqueta
| Item | Evidência | Resultado |
|---|---|---|
| Cor madeira | faixa mediana #AD6F38, testeira #AF7038, cheek #A76C37, base #A46833; R p5–p95 154–185 | ✅ faixa do dossiê |
| Veio/material | a 100%: laranja uniforme; a 300%: poros = tracinhos horizontais curtos distribuídos por igual (confete impresso) + bandas retas horizontais | ❌ ainda laminado/MDF; nogueira real tem veio contínuo irregular, não dashes. Maior divergência de "temperatura" a 100% |
| Painel | grafite (medianas #3E4144 topo / #282B2E base), micropontilhado uniforme tipo lixa a 300%, riscos retos diagonais desenhados (MIXER/OUTPUT) | ⚠️ cor ✅; textura sintética |
| Divisórias | 1 px, horizontal de MODIFIERS igual às verticais | ✅ |
| Plaqueta | 128×59 px (2,17:1), margem direita ~60 px, 3 linhas, "oo" interligado, MUSIC INC. legível, minimoog bold | ✅ proporção/logo; ⚠️ fundo preto chapado e letras brancas "vetor limpo" vs. plaqueta acetinada gasta da foto |

### (e) Teclas
| Item | Evidência | Resultado |
|---|---|---|
| Contagem/faixa | 44 teclas (41–84), 26 brancas/18 pretas, sem rótulos, sem feltro vermelho | ✅ |
| Brancas | mediana #E8E5DC, variação por tecla medida (#E0DCD1–#E9E6DD) | ⚠️ teclas amareladas leem como colunas bege distintas a 100% (grupo à direita); banda cinza uniforme no topo de todas |
| Pretas | silhueta 23–24 px (55–58%), comprimento ~62%, frente chanfrada | ⚠️ tamanho ✅; forma ❌: retângulo chapado com **contorno interno retangular** visível a 300% e banda frontal preta — plástico de UI, não tecla com topo inclinado |

### (f) Desgaste
| Item | Evidência | Resultado |
|---|---|---|
| Determinismo | md5 do teste = md5 do agente 2 (`b36ecb21…`); modos 1/2 diferem só nos botões MODE | ✅ |
| Invisível a 100% | nenhum arranhão chama atenção | ✅ (exceto amarelamento de teclas, (e)) |
| Perceptível a 200–300% | plástico, baquelite, painel, madeira e marfim todos mostram marcas | ⚠️ limiar cruzado, mas naturalidade falha: poros-dash da madeira, lixa do painel, riscos retos, estrias regulares das rodas leem "textura gerada", não uso |
| Equilíbrio | plástico/painel mais gastos que madeira/teclas; plaqueta quase nova | ⚠️ melhor que ciclo 1, ainda desequilibrado |

### (g) Som / automação / entrada externa (sem audição humana)
| Item | Evidência | Resultado |
|---|---|---|
| Testes do motor | `./build/engine_test`: **63/63 ok** — 110,0000 Hz; auto-oscila a 1000 Hz (emphasis 1), canta em 0,85, não em 0,65; graves caem (0,62); mod wheel 0 = 110 Hz exatos, máx. ~18 st pico a pico (131,7 Hz médios); low-note priority; pitch bend ±7 st; osc3 control off 5,83–350 Hz ignorando teclado, LO livre centro 2,73 Hz; envelopes tau, release 15 ms; glide log; reverse saw osc3; pulsos 29%/15%; sem reset de fase; mixer comprime 1,49×; contour 6,31 oitavas | ✅ itens verificáveis |
| Entrada externa | barramento real, gated pelo loudness, switch/volume, feedback normalizado desplugável; RMS 0,183 c/ nota, 0,0000 sem nota/switch off | ✅ |
| OVERLOAD | drive pré-switch: 1,75 forte, 0,35 baixo, 1,75 switch off, 0,00 saída alta sozinha, 1,06 feedback | ✅ |
| Demos 01–06 | 48 kHz estéreo, pico 0,891 nas seis, RMS 0,1475–0,2557, nenhuma silenciosa/clipada | ✅ |
| Automação | 47 parâmetros, sem `skin`/`lfoRate` (grep), extras só automação (drift/legato/velocity/unisonDetune) com defaults fiéis (velocity 0, legato on, drift 2,5) | ✅ |
| **A-440** | somado depois do motor a nível fixo 0,12 (`PluginProcessor.cpp:226-232`), **ignora POWER, MAIN OUTPUT e VOLUME** | ❌ com POWER desligado o tom continua audível — comportamento perceptível e errado |
| **VOLUME phones** | os dois knobs VOLUME do OUTPUT compartilham o parâmetro `volume` (`PluginEditor.cpp:1435,1438`) — giram juntos | ❌ no original são independentes; girar um e o outro acompanhar é divergência perceptível de comportamento |
| Incertezas abertas | LO −48×−60 st; pulso 29×35%; taper mod wheel (família certa, expoente incerto); referência nota 60 do keyboard control; amplitudes por forma de onda; tapers de knob; glide tau até 10 s vs. spec 1 s/oitava (declarado agente 4); drift de aquecimento ausente; vazamento da mod wheel não modelado | ❌ neste critério, "idêntico" não se afirma com escolhas arbitrárias abertas — mesmo documentadas |

### (h) Adições / faltas
| Item | Evidência | Resultado |
|---|---|---|
| Painel | sem presets, sem folha de patch, sem skin, sem LFO RATE/rockers pretos do reissue; única adição = MONO/POLY/UNISON | ✅ |
| Automação | sem skin/lfoRate em lugar nenhum (só comentários) | ✅ |
| Faltas | nenhuma estrutural; restam forma/material (b–f) e comportamento (A-440, VOLUME phones) | ⚠️ |

## Lista priorizada acionável

**P0 — perceptível a 100% / comportamento errado:**
1. [Agente 4] A-440 respeitar POWER + MAIN OUTPUT + VOLUME (nível pelo
   caminho de saída, não soma fixa pós-motor).
2. [Agentes 4/2] VOLUME do PHONES independente do VOLUME principal (ou
   justificar em definitivo); dois knobs girando juntos reprova sozinho.
3. [Agente 3] Madeira nogueira de verdade: veio contínuo irregular e
   poros como textura, não tracinhos; quebrar o laranja uniforme a 100%
   sem sair da mediana #AD6F38; cheeks com chanfro/sombra.
4. [Agente 1] Tampas sem ápice/fatia de pizza (cone suave, matiz neutro);
   saia do seletor cônica facetada legível, ponteiro legível a 100%.
5. [Agente 3/2] Linhas do MIXER de EXTERNAL/NOISE ligando aos knobs da
   direita (hoje flutuam); MONO/POLY/UNISON como plástico do painel, sem
   gloss/fio de luz de UI.

**P1 — perceptível a 200–300%:**
6. [Agente 2] Rockers com inclinação acetinada (ΔL entre metades menor,
   sem contorno preto duro); PHONES como jack metálico fino; piloto como
   lente; parafusos fora do "MOD."; estrias das rodas irregulares.
7. [Agente 1] Símbolos WAVEFORM finos/legíveis; apóstrofos colados aos
   numerais RANGE; respiros ≥6 px texto×divisória (OSC.3 CONTROL, FILTER
   MODULATION) e folga real no "−5×200"; serigrafia menor/arejada.
8. [Agente 3] Teclas pretas sem contorno interno (topo inclinado, chanfro);
   amarelamento das brancas abaixo do limiar a 100%; painel sem lixa
   uniforme nem riscos retos; plaqueta acetinada/gasta.
9. [Agente 3] Passo de fileiras regular (88/102 → uniforme) e proporções
   mais perto da foto (painel 41,1→~39,7%) se o respiro permitir.

**P2 — fidelidade sonora fina:**
10. [Agentes 4/6] Fechar/medir: LO, pulso largo, tapers, amplitudes por
    forma de onda, referência do keyboard control, glide por oitava,
    drift de aquecimento.

## Conclusão

REPROVADO no critério +200%. O ciclo 2 resolveu a estrutura: proporções,
colunas, rodas, jacks, logo, teclas pretas, automação limpa, entrada
externa e OVERLOAD estão corretos e medidos (63/63 testes). O que reprova
agora é acabamento e dois comportamentos: madeira laminada, tampas em
cone, linhas flutuantes do MIXER, botões MODE de UI, teclas pretas com
contorno interno, serigrafia genérica, A-440 fora do caminho de saída e
VOLUME phones acoplado. Qualquer um deles, sozinho, reprova neste
critério. Ciclo 3 deve começar pelos P0 1–5.
