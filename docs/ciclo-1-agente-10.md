# Ciclo 1 — Agente 10 (JUIZ 3, critério +200%): veredito

## VEREDITO: REPROVADO ❌

Método independente: leitura do screenshot `painel-ciclo1-teste.png` (1280×760)
a 100% e em crops 300% por seção (PIL, `/tmp/crops10/`), medição de pixels
(divisórias, alturas, plaqueta, teclas, rodas, piloto, cores medianas),
comparação com as 4 referências de Gabriel (alvo vintage; a frontal limpa
`image-86e6b306.png` é reissue — sem LFO RATE/rockers pretos, confirmado
ausente), dossiês visual/sonoro, registros dos agentes 1–4 e 7,
`./build/engine_test` executado (48/48 `ok`, exit 0) e medição das demos
01–06. **Limite declarado: sem audição humana** — som julgado por
especificação/medição. Nenhum código editado.

Resumo: o ciclo 1 corrigiu os erros grosseiros da v0.5 (rodas, cores,
orientações, plaqueta, escalas, modulação, auto-oscilação). Mas no critério
deste juiz — *qualquer* divergência perceptível reprova — restam divergências
perceptíveis a 100% (proporção do painel, colisões de serigrafia, rodas em
pílula, madeira laminada, logo) e violações de regra na automação
(`skin`, `lfoRate`). Não é "idêntico"; é "muito próximo em layout".

## Tabela item × evidência × resultado

### (a) Proporções / colunas
| Item | Evidência medida | Resultado |
|---|---|---|
| Proporção janela | 1280×760 = 1,684:1 (real ~1,67:1) | ✅ ok |
| Alturas | testeira 34px=4,5% (alvo ~6%); **painel 380px=50,0% (alvo ~40%, +10pp)**; faixa 114px=15,0% (alvo ~15%); teclado 204px=26,8% (alvo ~30%, −3,2pp); base 3,7% | ❌ painel alto demais — silhueta diferente da frontal vintage, onde o painel é baixo e arejado |
| Colunas (largura útil 1224px, divisórias x=210/520/820/1110/1212) | CONTROLLERS 14,9% (alvo 14); **OSC BANK 25,3% (alvo 22, +3,3pp)**; MIXER 24,5% (25); MODIFIERS 23,7% (25); **OUTPUT+POWER 11,6% (alvo ~14, −2,4pp)** | ❌ fora de "poucos pp" em OSC BANK/OUTPUT; é a causa-raiz das colisões em MODIFIERS/OUTPUT |
| Painel das rodas | 182px=14,9% da largura (alvo ~13%); teclas 85,9% (alvo ~84%) | ⚠️ divergência menor, perceptível na comparação lado a lado |

### (b) Knobs + escalas
| Item | Evidência | Resultado |
|---|---|---|
| Tamanhos relativos | FREQUENCY 60 > seletor 54 (0,90) > contínuo 47 (0,78), código `placeKnob` | ✅ razões do dossiê §1.4 |
| Tampas | seletor pequena/saia dominante, contínuo ~58%, FREQUENCY disco dominante com anel preto visível (crop 300%) | ✅ contraste-assinatura presente |
| Material da tampa | cone de luz cinza, sem branco estourado; **mas todas as tampas contínuas são clones idênticos** (mesmo cone/padrão em todos os knobs, crop MIXER/MODIFIERS) | ❌ clonagem perceptível a 200–300%; original varia por knob/ângulo |
| Saia contínuo | flautas leem como segmentos de engrenagem marcados a 300%, silhueta não é "quase circular" como §1.3 | ❌ ondulação forte demais |
| Ponteiro seletor | braço fino até a borda + linha na tampa | ✅ |
| Escalas | LO/32'…2', símbolos, −7…+7 ímpares, 0–10 pares, M-SEC./SEC., sem leitura digital | ✅ conteúdo |
| **Colisões de serigrafia** | (1) símbolos superiores de WAVEFORM **sobrepostos ao título "WAVEFORM"** nos 3 osc; (2) "0" do TUNE encostado/sobre "TUNE"; (3) "0" do CUTOFF sobre "FREQUENCY"; (4) **"5" do ATTACK + "200" do DECAY leem "5200"** nas duas fileiras de MODIFIERS — leitura ambígua; (5) "8" do AMOUNT OF CONTOUR fundido com a escala do VOLUME de OUTPUT ("−28"); (6) "8" do VOLUME superior coberto pelo rocker MAIN OUTPUT; (7) rótulo "OSC.3/CONTROL" cortado pela divisória à esquerda; (8) "FILTER/MODULATION" encostado na divisória | ❌ reprova sozinho no critério "nenhuma colisão ou leitura ambígua" |

### (c) Switches / rodas / power / phones / LEDs / modo
| Item | Evidência | Resultado |
|---|---|---|
| Código de cores/orientações | laranja 5 (OSC.3 vertical), azul 9 (WHITE/PINK vertical), branco GLIDE/DECAY, POWER preto vertical; sem ponto preto; emenda central | ✅ |
| Cores amostradas | azul mediano ~#89A6AE (faixa #7FA3B0–#93BEC9); laranja saturado na faixa vintage; branco creme ~#DCD9D1 | ✅ |
| Tamanhos rockers | MIXER ~52×22; MODIFIERS 46×21; MAIN OUTPUT 40×20; GLIDE/DECAY ~38×15 | ❌ três tamanhos diferentes no mesmo painel; original é uniforme (declarado pelos agentes 2/3, continua divergência) |
| Linhas do MIXER | linhas dos switches de OSC2/OSC3 **flutuam sem ligar a knob nenhum** (crop MIXER) | ❌ no original cada linha liga VOLUME↔switch |
| Rodas PITCH/MOD. | claras 32×98px (~48% da altura do painel das rodas), ponto escuro (pitch centrado, mod embaixo) | ⚠️ tamanho ok |
| Forma das rodas | **pílulas arredondadas inteiras dentro da fenda, com nervuras horizontais fortes tipo persiana** (crop 300%) | ❌ original: cilindro fino que some nas extremidades da fenda; aqui lê como slider |
| GLIDE/DECAY | lado a lado acima das rodas; **sem os 2 jacks de footswitch do vintage** | ❌ layout do vintage é empilhado à direita + jacks (declarado, continua falta) |
| POWER/piloto | faixa 40px, rocker preto vertical, ON embaixo; núcleo vermelho 15px (~0,32× knob contínuo) | ✅ tamanho; ⚠️ halo/glow vermelho grande demais a 100% |
| "ON" do MAIN OUTPUT | **atravessado pela divisória da faixa POWER** | ❌ colisão (agente 7 já apontou) |
| PHONES | aro Ø~29px (~0,55× contínuo), furo preto, rótulo acima; "8" da escala encosta no aro | ⚠️ quase; colisão menor |
| OVERLOAD | lente escura com aro à direita do EXTERNAL INPUT VOLUME, rótulo acima | ✅ posição/forma; ❌ comportamento: acende por `outputLevel > 0.85` (`PluginEditor.cpp:1526`), não por drive do external input como no original |
| MONO/POLY/UNISON | única adição no painel, plástico de rocker | ⚠️ permitido, mas **a emenda central cruza o texto "MONO"** e os botões são grandes demais vs. escala do painel |

### (d) Madeira / painel / plaqueta
| Item | Evidência | Resultado |
|---|---|---|
| Cor madeira | faixa mediana #AD6F39, testeira #BF7B3E, cheek #A96A34 (faixa do dossiê #A96A34–#C07030) | ✅ |
| Veio da madeira | faixas horizontais uniformes, contraste baixo demais e regular demais (crop plaqueta/faixa) | ❌ lê como laminado/MDF a 100–300%; nogueira real tem variação irregular de veio/poro (agente 3 admitiu "limpa/laminada") |
| Painel | grafite mediano #36383B–#3C3F42, sem escovado, micropontilhado | ✅ cor/textura |
| Divisórias | verticais finas ok; **horizontal de MODIFIERS grossa e clara demais**, lê como régua bege | ❌ original: linha fina como as demais |
| Títulos | peso regular, na base das colunas | ✅; ⚠️ grandes em relação aos rótulos vs. original (serigrafia original é bem menor/arejada) |
| Plaqueta | 140×64px = 2,19:1, margem direita ~41px, 3 linhas moog/MUSIC INC./minimoog | ✅ proporção/posição |
| Logo "moog" | texto com kerning fechado, **"oo" não interligado**, "g" com descendente comum | ❌ não é o desenho original; perceptível a 100% para quem conhece |

### (e) Teclas
| Item | Evidência | Resultado |
|---|---|---|
| Contagem | 44 teclas (26 brancas/18 pretas), sem rótulos, sem feltro vermelho | ✅ |
| Brancas | mediana #E5E2D9, branco quente, separações finas | ✅; ⚠️ gradiente bege uniforme em todas (clonagem) |
| Pretas: comprimento | 125px/204px = 61% (alvo 60–65%) | ✅ |
| **Pretas: largura** | **18px / branca 40,5px = 44% (alvo 55–60%)** | ❌ estreitas demais, perceptível a 100% vs. frontal; `setBlackNoteWidthProportion(0.58)` não entrega 58% medidos |
| Pretas: forma | retângulos chapados com banda glossy no topo | ❌ sem chanfro/inclinação convincente a 300% |

### (f) Desgaste
| Item | Evidência | Resultado |
|---|---|---|
| Determinismo | md5 do screenshot = md5 do agente 3 (`f0abc4a0…`) | ✅ sem flicker |
| Plástico/baquelite/rockers | micro-riscos, oleosidade, desbotamento perceptíveis a 300%, invisíveis a 100% | ✅ no critério |
| Madeira/teclas/painel | desgaste quase imperceptível mesmo a 300% (faixa/teclas limpas demais); alguns riscos nos rockers azuis leem "desenhados" (diagonais retas) | ⚠️ desequilíbrio: plástico envelhecido, madeira/marfim novos |
| Coerência de uso | maior em controles usados | ✅ em geral |

### (g) Som / parâmetros / automação (sem audição humana)
| Item | Evidência | Resultado |
|---|---|---|
| Testes do motor | `./build/engine_test`: **48/48 ok** — afinação 110,0000 Hz; auto-oscila a 1000 Hz com emphasis 1, já canta em 0,85, não canta em 0,65; graves caem com emphasis (razão 0,62); mod wheel 0 = sem modulação, fonte = osc3/noise; low-note priority; pitch bend ±7 st; osc3 control off 6,67–440 Hz ignorando teclado; envelopes em tau, release 15 ms; glide log; reverse saw osc3; pulsos 29%/15%; sem reset de fase; mixer comprime (1,49×); feedback estável; LO −48 st | ✅ todos os itens verificáveis do dossiê corrigidos |
| Demos 01–06 | 48 kHz estéreo, pico 0,891 em todas, RMS 0,1475–0,2557, nenhuma silenciosa/clipada | ✅ |
| Defaults dos extras | velocity 0, legato on (single trigger), drift 2,5 cents, mode Mono, extOn off, modMix 0 (osc3) | ✅ fiéis no default |
| **External input real** | `BusesProperties().withOutput(...)` apenas (`PluginProcessor.cpp:104`) — **não há barramento de entrada**; o "external input" só recebe o feedback interno | ❌ falta funcional vs. original (entrada de áudio real + truque de feedback) |
| Incertezas não resolvidas | LO −48 vs −60 st; pulso largo 29 vs 35%; contour 4 vs ~6,3 oitavas; profundidade mod filtro 2,0 (fontes 1,25–2,45); base absoluta osc3 livre 55 Hz arbitrária; taper quadrático da mod wheel arbitrário; referência nota 60 do keyboard control arbitrária; amplitudes por forma de onda e tapers de knob não implementados; drift de aquecimento ausente | ❌ no critério +200%, "idêntico" não pode ser afirmado com 9 escolhas arbitrárias/divergentes abertas — mesmo documentadas |

### (h) Adições / faltas
| Item | Evidência | Resultado |
|---|---|---|
| Painel | sem presets, sem folha de patch, sem seletor de skin, sem LFO RATE/rockers pretos do reissue; única adição visível = MONO/POLY/UNISON | ✅ |
| **Automação** | parâmetro **`skin` ("Skin", Realista/Cartoon)** ainda exposto (`PluginProcessor.cpp:97`) e **`lfoRate` ("LFO Rate (unused)")** (`:39`) | ❌ viola "sem skin em lugar nenhum" e "adições proibidas inclusive na automação"; Gabriel verá "Skin" e "LFO Rate (unused)" na DAW |
| Faltas vintage | jacks de footswitch GLIDE/DECAY; entrada de áudio externa; logo interligado | ❌ (ver acima) |

## Lista priorizada acionável (por agente responsável)

**P0 — reprova sozinho:**
1. [Agente 3/layout] Painel 50%→~40% da altura e colunas OSC BANK 25,3%→~22%,
   OUTPUT+POWER 11,6%→~14%; sem isso as colisões não têm conserto limpo.
2. [Agente 1] Eliminar as 8 colisões de serigrafia listadas em (b), em
   especial WAVEFORM×símbolos e o "5200" ambíguo de MODIFIERS.
3. [Agente 4] Remover `skin` e `lfoRate` da automação (ou esconder de forma
   que não apareçam na DAW); regra é "em lugar nenhum".
4. [Agente 4] Barramento de entrada de áudio real para o EXTERNAL INPUT
   (mantendo o feedback como truque), e OVERLOAD acendendo pelo nível do
   caminho externo, não pela saída.
5. [Agente 2] Rodas como cilindro fino que some na fenda (sem pílula
   nervurada); GLIDE/DECAY empilhados + jacks de footswitch do vintage.
6. [Agente 3] Teclas pretas com largura medida 55–60% da branca (hoje 44%).

**P1 — perceptível a 100–300%:**
7. [Agente 3] Madeira com veio irregular de nogueira (não faixas laminadas);
   divisória horizontal de MODIFIERS fina como as verticais.
8. [Agente 2] Logo "moog" vetorial com "oo" interligado; rockers de tamanho
   uniforme; linhas do MIXER ligando cada VOLUME ao seu switch; "ON" do
   MAIN OUTPUT fora da divisória; emenda fora do texto MONO/POLY/UNISON;
   halo do piloto menor.
9. [Agente 1] Tampas de knob não-clonadas (variação por knob); flautas do
   contínuo mais rasas (silhueta quase circular).
10. [Agentes 1–3] Desgaste equilibrado: madeira/marfim/painel no mesmo nível
    sutil do plástico; riscos menos "desenhados".

**P2 — fidelidade sonora fina (documentar ou medir):**
11. [Agentes 4/6] Fechar ou medir as incertezas: LO, pulso largo, contour,
    profundidade de modulação do filtro, base do osc3 livre, taper da wheel,
    referência do keyboard control, amplitudes por forma de onda, tapers.

## Conclusão

REPROVADO no critério +200%. O instrumento está reconhecível e funcionalmente
muito fiel no comportamento verificável (48/48 testes), mas proporção do
painel, colisões de serigrafia, rodas, madeira, teclas pretas estreitas,
logo, `skin`/`lfoRate` na automação e ausência de entrada externa são
divergências perceptíveis — e qualquer uma delas, sozinha, reprova neste
critério. Ciclo 2 deve começar pelos P0 1–6.
