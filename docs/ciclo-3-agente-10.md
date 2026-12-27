# Ciclo 3 — Agente 10 (JUIZ 3, critério +200%, máximo): veredito

## VEREDITO: REPROVADO ❌

Método independente (sem ler os vereditos dos juízes 8/9 deste ciclo):
screenshot `painel-ciclo3-teste.png` (1280×760, md5
`f0179825410b44526519f5498e6678b0`, idêntico ao do agente 2 e ao modo 0;
modos 1/2 diferem só nos botões MODE, 1798/1797 px no bbox dos botões)
lido a 100% e em crops 300–400% PIL/NEAREST em `/tmp/j10c3/` (OSC BANK,
CONTROLLERS, MIXER, MODIFIERS, OUTPUT, rodas, plaqueta, teclas, madeira,
knobs isolados), com medição de pixels e medianas de cor; referências
`image-86e6b306.png` (reissue frontal — geometria; alvo vintage, sem
copiar LFO RATE/rockers pretos), `image-e8eb9da5.png`,
`image-f0151095.png`, `image-fc2a4c7f.png` (vintage), com crops próprios
da frontal (OSC, rodas); dossiês `referencias-visuais.md` (§7) e
`referencias-sonoras.md`; registros ciclo 3 agentes 1, 2, 3, 4 e 7;
vereditos ciclo 2 agentes 8, 9 e 10 conferidos item a item abaixo.
Som: `./build/engine_test` rodado por mim (**79/79 ok, exit 0**), demos
01–06 medidas, código de automação/A-440/phones/entrada externa
conferido (`Source/Engine.h`, `PluginProcessor.cpp`, `PluginEditor.cpp`).
**Limite declarado: sem audição humana** — som julgado por
especificação/medição/comportamento, não por timbre ouvido.
Nenhum código editado; sem repo/push.

Resumo: o ciclo 3 corrigiu os dois comportamentos que reprovaram o
ciclo 2 (A-440 fora do caminho de saída; VOLUME do PHONES acoplado) e
quase todos os P0 visuais (logo "maog", linhas flutuantes do MIXER,
tampas em cone "fatia de pizza", laranja ferrugem, teclas pretas
largas, mancha bege). É um Minimoog muito convincente a 100%. Mas o
critério deste juiz é *idêntico ao Model D vintage* — qualquer
divergência perceptível reprova — e restam divergências perceptíveis a
100% (tampas como domo branco de pérola sem escovado radial, madeira
clara de veio "motion-blur" laminado, rodas-cápsula quadriculadas,
botões MODE de UI, teclas pretas retângulos-clone, serigrafia
genérica grande) e funcionais (o VOLUME do PHONES amplifica a saída
principal em até +25%; incertezas sonoras abertas). Não é "idêntico";
é "muito próximo". Como este é o último ciclo, a lista final é
registro do que separa o resultado do idêntico, não pedido de ciclo 4.

## Conferência das correções do ciclo 2 (juízes 8/9/10)

| Item ciclo 2 | Estado ciclo 3 (evidência minha) |
|---|---|
| A-440 ignora POWER/MAIN OUTPUT/volume | ✅ no motor, mesmo `outputGain()` das vozes (`Engine.h:141-144,573-584`); testes: silêncio exato 0,0000 em cada controle, 440,0000 Hz, RMS 0,1059 no máximo, razão 2,0000 ao seguir o volume |
| Dois VOLUME do OUTPUT giram juntos | ⚠️ parâmetro próprio `volumePhones` (default 0,8) e knob independente (`PluginEditor.cpp:1715`); **mas** a semântica é atenuador em série normalizado: phones em 1,0 = **1,2500×** a saída principal (teste do próprio motor) — no original o VOLUME do PHONES não amplifica nem atenua a saída principal (ver g) |
| Logo lê "maog", MUSIC INC. cinza com risco | ⚠️ lê "moog" com "oo" em infinito e MUSIC INC. branco sem risco; forma/peso ainda divergem (ver d) |
| Linhas MIXER EXTERNAL/NOISE flutuantes | ⚠️ ligam switch↔knob nas 5 fileiras; as da direita terminam encostando no numeral "2" da escala (crop MIXER 300%) |
| Tampas cone "fatia de pizza" cinza-azuladas | ⚠️ ápice/setor sumiram e clarearam; viraram domo branco liso sem escovado radial (ver b) |
| Saia do seletor disco preto plano | ⚠️ cone com volume; as 12 facetas leem raios de roda/spokes a 300% (ver b) |
| Símbolos WAVEFORM chunky, apóstrofos flutuando | ⚠️ um ciclo por símbolo, mais finos; pulsos ainda leem "fL"/pilha e apóstrofos seguem altos (ver b) |
| Rockers retângulos de UI, laranja ferrugem | ⚠️ sem contorno duro, laranja vivo (amostra 240,110,50 / 235,94,31; canal B 31–55, acima da faixa do dossiê); material ainda chapado (ver c) |
| MONO/POLY/UNISON botão de UI | ❌ mesmo plástico declarado, mas forma/tamanho/gloss seguem de UI (50×22 vs. rocker 45×16; ver c) |
| Estrias das rodas regulares tipo persiana | ⚠️ irregulares; a face virou cápsula quadriculada (ver c) |
| Madeira laminada laranja, poros-confete | ❌ variação zonal entrou, mas a 100% segue clara/laranja com veio esticado tipo laminado e poros em fileiras de tracinhos a 300% (ver d) |
| Teclas pretas largas/chapadas, brancas bege | ⚠️ silhueta 21–22 px e comprimento ~60% medidos, sem mancha bege; forma segue retângulo-clone (ver e) |
| KEYBOARD CONTROL fora do layout, respiros | ⚠️ "1"/"2" à esquerda e título entre os rockers; os dígitos caem **à esquerda da divisória x=784, dentro da coluna MIXER**, colados no WHITE/PINK (crop MIXER) |
| PHONES rosca cinza, piloto LED | ⚠️ aro em anéis e lente menor; ainda donut metálico e LED vermelho saturado a 300% (ver c) |
| Cheeks tiras planas; passo de fileiras 88/102 | ❌ inalterados (layout aprovado): cheek 26 px chapada, fileira 3 cai 14 px |
| Proporções vs. foto (desvios ≤1,4 pp) | ❌ inalteradas: 48/312/124/244/32 px = 6,3/41,1/16,3/32,1/4,2% vs. foto 7,7/39,7/17,4/32,3/2,9% (§7.2) |
| Incertezas sonoras P2 | ❌ abertas e documentadas, sem mexida (agente 4 §4; ver g) |

## Tabela item × evidência × resultado

### (a) Proporções / colunas
| Item | Evidência medida | Resultado |
|---|---|---|
| Janela/colunas | 1280×760 = 1,684:1; divisórias x=195/466/784/1055/1205 → 13,8/22,1/25,9/22,1/12,2/3,9% | ✅ colunas exatas do §7.2 |
| Alturas | testeira 48, painel 312, faixa 124, teclado 244, base 32 px | ❌ desvios de até 1,4 pp da foto (painel +1,4, testeira −1,4, base +1,3) — perceptível lado a lado; neste critério, divergência |
| Fileiras do painel | passo 88/102 px assimétrico (declarado) | ❌ a fileira OSC-3/MIXER-3 "cai" 14 px; no original o passo é regular |
| Painel das rodas/teclas | rodas 148 px (11,6%), teclas 1080 (84,4%), passo da branca 41,5 px | ✅ |
| Cheeks/testeira | cheeks de 26 px chapadas sem chanfro de profundidade; parafusos da testeira como pontos escuros marcados a 100% | ❌ tira laranja plana colada na borda; no instrumento há espessura, sombra lateral e parafusos discretos |

### (b) Knobs + escalas
| Item | Evidência | Resultado |
|---|---|---|
| Tamanhos/tampas (razões) | FREQUENCY Ø51 > seletor Ø46 > contínuo Ø40; tampas 64/37/58% | ✅ razões §1.4 |
| Tampa de alumínio | centro do CUTOFF (205,204,204), máximo de luminância 241 — acima da mediana da tecla branca (#E8E5DC); superfície lisa com brilho de domo, **sem escovado radial nem cone torneado** visível a 300–400% (crops knob_freq/OSC × frontal, onde o escovado radial é a assinatura) | ❌ lê pérola/plástico branco polido, não alumínio escovado; perceptível a 100% em FREQUENCY/CUTOFF |
| Saia do seletor | 12 facetas legíveis como raios/spokes convergindo à tampa; ponteiro em cunha branca larga de ponta truncada | ❌ baquelite cônica real tem facetamento sutil de brilho, não raios desenhados; o ponteiro lê mais largo/branco que o braço triangular do original |
| Saia contínuo/FREQUENCY | silhueta quase circular, anel estriado fino, ponto branco até a borda | ✅ forma; ⚠️ ponto alongado lê "risco" a 300% |
| Escalas (conteúdo) | LO/32'…2', símbolos, −7…+7 ímpares, 0–10 pares, CUTOFF −4…+4, M-SEC./SEC., OSC-3/NOISE; sem leitura digital | ✅ |
| Símbolos WAVEFORM | caixa ~11×7,5 px, um ciclo; pulsos da direita leem "fL"/retângulos empilhados a 300%, tri-serra × serra quase iguais a 100% | ❌ serigrafia original é fina e legível no mesmo tamanho relativo |
| Numerais/respiros | sem sobreposição dura; mas "200" encosta no tick/skirt e o "−5" vizinho lê "200−5" nas duas fileiras de MODIFIERS; linha do MIXER encosta no "2"; "LO" com tick atravessando o glifo; apóstrofos de 16'/8' altos e destacados | ❌ abaixo dos respiros do §7.5 e perceptível a 200–300% |
| Serigrafia (fonte) | sans genérica, títulos/rótulos grandes e espaçados vs. original arejado e pequeno | ❌ a 100% o painel lê "UI desenhada", não serigrafia vintage |

### (c) Switches / rodas / power / phones / LEDs / modo
| Item | Evidência | Resultado |
|---|---|---|
| Cores/orientações/estado | laranja 5 (OSC.3 vertical), azul 9 (WHITE/PINK vertical), branco GLIDE/DECAY empilhados + jacks, POWER preto vertical; estado inverte as metades | ✅ semântica |
| Material do rocker | metades de tom chapado (azul saliente medido #8AB6BF, pálido/ciano vs. azul-ardósia vintage; laranja com B 31–55), emenda reta, riscos diagonais desenhados visíveis a 300% | ❌ lê botão bicolor de UI, não plástico inclinado acetinado em recesso |
| Linhas do MIXER | 5 fileiras ligam switch↔knob | ⚠️ corrigido; as da direita encostam no numeral "2" |
| Rodas | face clara 12 px medidos a y=640 (x=78–89 e 139–150; ~14 com AA) em fenda ~19,5 px, ponto Ø~4,5 (pitch centro, mod embaixo), centro #D4CFC1 | ✅ proporção §7.1 |
| Forma/estrias das rodas | extremidades em semicírculo de cápsula/pílula, estrias horizontais + laterais formando **grade quadriculada** a 300%; tracinhos de centro dos dois lados do PITCH sem correspondente no original | ❌ cilindro que some na fenda não se forma; lê slider/cápsula impressa |
| GLIDE/DECAY + jacks | empilhados com ON, jacks à esquerda | ⚠️ rockers brancos grandes e chapados (52×17) leem pastilha; porca hexagonal regular = cartoon a 300% |
| POWER/piloto/PHONES/OVERLOAD | POWER preto vertical com ON; OVERLOAD escuro à direita do EXTERNAL INPUT VOLUME, ligado ao drive externo | ✅ posição/comportamento; ❌ piloto vermelho saturado tipo LED moderno e PHONES como donut metálico grosso a 300% |
| MONO/POLY/UNISON | única adição, sem emenda no texto, acende um por vez (diff de modos confinado aos botões) | ❌ 50×22 px, maiores que os rockers vizinhos (45×16), pretos glossy com fio de luz — botão de UI moderna, não plástico do painel; a área de CONTROLLERS abaixo segue vazia/morta vs. densidade do original |

### (d) Madeira / painel / plaqueta
| Item | Evidência | Resultado |
|---|---|---|
| Cor madeira | faixa mediana #B0743D, testeira #A9703D, cheeks #AF7339/#B17239 — dentro da faixa do dossiê | ✅ mediana |
| Veio/material | a 100%: clara, quente e uniforme; a 300%: veio horizontal esticado tipo motion-blur com bandas retas e poros como tracinhos escuros em fileiras quase regulares (crop wood/plaque) | ❌ ainda laminado/MDF claro, não nogueira walnut das fotos vintage; maior divergência de "temperatura" a 100% |
| Painel | grafite #3D4144 no topo → #282C30 na base (gradiente vertical de vinheta), textura casca-de-laranja uniforme a 300% | ⚠️ cor ✅; gradiente/textura sintéticos, sem o metal fosco irregular do original |
| Divisórias | 1 px, horizontal de MODIFIERS igual às verticais | ✅ |
| Plaqueta | 128×60 px medidos (x=1066–1193, y=392–451; 2,13:1), margem/posição certas, 3 linhas, "oo" interligado lendo "moog" | ✅ geometria/leitura; ❌ fundo preto chapado de vetor limpo, "MUSIC INC." em bold pesado demais e letras brancas perfeitas vs. plaqueta acetinada gasta da foto; o "m"/"g" não têm as proporções do logo original a 300% |

### (e) Teclas
| Item | Evidência | Resultado |
|---|---|---|
| Contagem/faixa | 44 teclas (26 brancas/18 pretas), sem rótulos, sem feltro vermelho | ✅ |
| Brancas | mediana #E8E5DC, sem colunas bege a 100%, lábio frontal presente | ⚠️ degradê vertical idêntico tecla a tecla e separadores fracos demais — lê teclado de UI clonado a 300% |
| Pretas | silhueta 21–22 px a y=620 (52–53% do passo 41,5), comprimento ~147/244 ≈ 60% | ✅ tamanho; ❌ forma: retângulo chapado de cantos frontais arredondados, sem topo inclinado/chanfro legível, com risquinhos verticais desenhados e clones idênticos — plástico de UI, não tecla acetinada |

### (f) Desgaste
| Item | Evidência | Resultado |
|---|---|---|
| Determinismo | md5 do teste = agente 2 = modo 0; modos diferem só nos botões MODE | ✅ |
| Invisível a 100% | nenhum arranhão individual chama atenção | ✅ (a madeira clara uniforme é material, não desgaste) |
| Perceptível a 200–300% | marcas em plástico, painel, madeira, teclas e tampas | ⚠️ limiar cruzado, naturalidade falha: poros em fileira, grade das rodas, riscos diagonais retos nos rockers, risquinhos verticais nas pretas e dither das tampas leem "textura gerada", não uso |
| Equilíbrio | plástico/painel mais marcados que plaqueta (quase nova) e tampas (domo liso) | ⚠️ melhor que os ciclos 1–2, ainda desequilibrado entre materiais |

### (g) Som / automação / entrada externa / A-440 / phones (sem audição humana)
| Item | Evidência | Resultado |
|---|---|---|
| Testes do motor | `./build/engine_test`: **79/79 ok** — 110,0000 Hz; auto-oscila a 1000 Hz (emphasis 1), canta em 0,85, não em 0,65; graves caem (0,6234); mod wheel 0 = 110 Hz exatos, máx. ~18 st pico a pico; low-note priority; pitch bend ±7 st; osc3 control off 5,83–350 Hz ignorando teclado, LO livre centro 2,73 Hz; envelopes tau, release 15 ms; glide log; reverse saw osc3; pulsos 29%/15%; sem reset de fase; mixer comprime 1,4944×; contour 6,3137 oitavas | ✅ itens verificáveis |
| Entrada externa/OVERLOAD | barramento estéreo "External Input" (`PluginProcessor.cpp:111`), gated pelo loudness, switch/volume (razão 4,9995), feedback normalizado; OVERLOAD pelo drive pré-switch (1,7452 forte, 0,3490 baixo, responde switch off, saída alta sozinha 0,0000) | ✅ |
| A-440 | no caminho de saída: silêncio exato com POWER/MAIN OUTPUT/volume/phones zerados, 440,0000 Hz, nível segue os volumes | ✅ comportamento; ⚠️ nível (pico 0,15 no ganho 1,0) é escolha, não medição de unidade real |
| **VOLUME phones** | knob/parâmetro independentes, mas ganho = principal × (phones/0,8): phones 0,4 = metade da saída principal, **phones 1,0 = +25% sobre a saída principal** (testes 0,5000/1,2500) | ❌ no original o VOLUME do PHONES é atenuador só do jack de fone: girá-lo não atenua nem amplifica a saída principal. Compromisso documentado de saída única, mas é divergência funcional perceptível em uso normal |
| Demos 01–06 | 48 kHz estéreo, pico 0,891 nas seis, RMS 0,1475–0,2557, nenhuma silenciosa/clipada | ✅ |
| Automação | 48 parâmetros, sem `skin`/`lfoRate` (grep: só comentários da remoção/migração), extras só automação (drift/legato/velocity/unisonDetune) | ⚠️ extras além da única adição permitida existem na automação (defaults fiéis: velocity 0, legato on, drift 2,5 ligado) — invisíveis no painel, mas não são o instrumento original |
| Incertezas abertas | LO −48×−60 st; pulso largo 29×35%; contour 6,31 oitavas vs. spec oficial 4; glide tau até 10 s vs. taxa por oitava; referência absoluta do keyboard control; tapers; amplitudes por forma de onda; drift de aquecimento ausente; vazamento da mod wheel não modelado | ❌ neste critério, "idêntico" não se afirma com escolhas arbitrárias abertas — mesmo documentadas com evidência |

### (h) Adições / faltas
| Item | Evidência | Resultado |
|---|---|---|
| Painel | sem presets, sem folha de patch, sem skin, sem LFO RATE nem rockers pretos do reissue, sem leituras digitais; única adição visível = MONO/POLY/UNISON | ✅ |
| Automação | sem skin/lfoRate em lugar nenhum; estado antigo carrega limpo (agente 7, executado) | ✅; ⚠️ extras de automação acima |
| Faltas | nenhuma estrutural; restam forma/material (b–f), semântica do phones e incertezas (g) | ⚠️ |

## Lista final do que separa do "idêntico" (registro, ciclo encerrado)

**P0 — perceptível a 100% / comportamento divergente:**
1. Tampas de alumínio como domo branco de pérola (máx. 241, acima da
   tecla branca) sem escovado radial/cone torneado; saia do seletor
   com raios de faceta e ponteiro em cunha larga.
2. Madeira clara/laranja de veio esticado tipo laminado a 100%,
   poros em fileiras a 300%; cheeks chapadas.
3. Rodas-cápsula quadriculadas com extremidades em semicírculo;
   GLIDE/DECAY pastilhas brancas; jacks hexagonais cartoon.
4. MONO/POLY/UNISON como botões de UI (50×22, glossy) maiores que os
   rockers do painel.
5. VOLUME do PHONES atenuando/amplificando (+25%) a saída principal.

**P1 — perceptível a 200–300%:**
6. Rockers bicolores chapados (azul ciano pálido #8AB6BF, laranja com
   B alto, riscos diagonais desenhados); piloto LED; PHONES donut.
7. Serigrafia genérica grande; símbolos de pulso ilegíveis; "200−5"
   justo, linha do MIXER no numeral "2", dígitos "1"/"2" dentro da
   coluna MIXER, apóstrofos altos.
8. Teclas pretas retângulos-clone sem chanfro/topo inclinado; brancas
   com degradê clonado; plaqueta vetor limpo com MUSIC INC. bold.
9. Alturas até 1,4 pp fora da foto; passo de fileiras 88/102;
   desgaste "textura gerada" e desequilibrado (plaqueta/tampas novas).

**P2 — fidelidade sonora fina:**
10. LO, pulso largo, contour 6,31×4 oitavas, tapers, amplitudes,
    referência do keyboard control, glide por oitava, drift de
    aquecimento, vazamento da mod wheel — abertos e documentados.

## Conclusão

REPROVADO no critério +200% (máximo). O ciclo 3 fechou a estrutura e
os comportamentos graves: proporções/colunas do dossiê, rodas
estreitas com jacks, logo legível, linhas do MIXER ligadas, teclas no
tamanho, automação limpa, entrada externa real, OVERLOAD pelo drive,
A-440 no caminho de saída e phones independente — 79/79 testes e
demos sãs, tudo conferido por medição própria. O que reprova é o
acabamento e uma semântica: tampas de pérola sem escovado, madeira
laminada clara, rodas-cápsula quadriculadas, MODE de UI, teclas-clone,
serigrafia genérica, desgaste gerado e o VOLUME do PHONES mexendo na
saída principal. Qualquer um deles, sozinho, reprova neste critério.
É um Minimoog convincente e íntegro — não é idêntico ao Model D
vintage.
