# Ciclo 3 — Agente 8 (JUIZ 1, rigidez normal, último ciclo): veredito

## VEREDITO: APROVADO ✅ (rigidez normal; divergências menores toleradas abaixo)

Reconhecível de imediato como Moog Minimoog Model D vintage em silhueta,
proporções, layout das cinco seções, código de cores, os três tipos de
knob, switches/rodas, madeira/plaqueta, teclado e comportamento sonoro
verificável. Conferi por mim — screenshot a 100%, crops 200–300%, medições
de cor/pixel e execução do motor — que as correções que faltavam no ciclo 2
foram feitas, inclusive as que reprovaram nos juízes 2/3: logo lê "moog",
linhas do MIXER ligam switch↔knob nas cinco fileiras, A-440 passa por
POWER/MAIN OUTPUT/volumes e o VOLUME do PHONES é independente. Restam
divergências menores de acabamento/material e incertezas sonoras
documentadas; nenhuma é estrutural e nenhuma salta a 100% como erro de
identidade que um conhecedor apontaria de imediato. Nos critérios mais
rígidos dos juízes 2/3 o julgamento é deles — aqui, aprovado.

## Evidência conferida (o que eu mesmo inspecionei/medi)

- Screenshot `painel-ciclo3-teste.png` (1280×760) lido a 100% e em crops
  PIL/NEAREST em `/tmp/j8c3/`: OSC BANK 300%, CONTROLLERS 300%, MIXER
  200%, MODIFIERS/OUTPUT 200%, plaqueta/madeira 300%, rodas/jacks 300%,
  teclas 200%, faixa de madeira 300%.
- Referências: `image-86e6b306.png` (frontal reissue — geometria, sem
  copiar LFO RATE/rockers pretos), `image-e8eb9da5.png` e
  `image-fc2a4c7f.png` (vintage), `image-f0151095.png` (perspectiva).
- Dossiês `docs/referencias-visuais.md` (incl. §7) e
  `docs/referencias-sonoras.md`; registros ciclo 3 agentes 1, 2, 3, 4 e 7;
  vereditos ciclo 2 agentes 8/9/10 conferidos item a item (tabela abaixo).
- `./build/engine_test` rodado por mim: **79/79 ok, exit 0**.
- Demos 01–06 medidas por mim: 48 kHz estéreo, pico 0,8910 nas seis,
  RMS 0,1475 / 0,2452 / 0,2557 / 0,1813 / 0,1717 / 0,1820, durações
  4,40–6,40 s — nenhuma silenciosa nem clipada.
- Determinismo: md5 do screenshot de teste =
  `f0179825410b44526519f5498e6678b0`, idêntico ao `painel-ciclo3-agente2.png`
  e ao modo 0; modos 1/2 diferem (só os botões MODE, conforme o testador).
- Cores amostradas por mim (mediana): faixa de madeira `#B0743C`,
  testeira `#A9703D` (faixa do dossiê `#A96A34–#C07030`); painel
  `#3C4044` (grafite); tecla branca `#EBE8E1` (branco quente); laranja do
  OSCILLATOR MODULATION `#E66130` (vermelho-laranja, não mais o
  `#D86735` amarronzado do ciclo 2); azul do MIXER `#80A5A9`.
- **Limite honesto: sem audição humana.** Som julgado por especificação do
  dossiê, comportamento paramétrico e medição, não por timbre ouvido.
  Nenhum código editado; sem repo/push.

## Correções do ciclo 2 (juízes 8/9/10) — conferidas

| Item ciclo 2 | Estado ciclo 3 (evidência minha) |
|---|---|
| Logo lê "maog", "MUSIC INC." cinza com risco | ✅ Crop 300%: lê "moog / MUSIC INC. / minimoog", "oo" interligado com contadores livres, sem risco atravessando |
| Linhas MIXER EXTERNAL/NOISE flutuando à esquerda | ✅ Crop MIXER: as 5 linhas ligam switch↔knob; EXTERNAL/NOISE à direita do switch até o knob |
| A-440 ignora POWER/MAIN OUTPUT/volume | ✅ Testes rodados: silêncio exato (0,0000) com POWER off, MAIN off, volume principal 0 ou phones 0; 440,0000 Hz, RMS 0,1059 no máximo |
| Dois VOLUME do OUTPUT giram juntos | ✅ `volumePhones` próprio (editor liga o knob de phones a ele); testes: phones 0,4 = metade (0,5000), 1,0 = 1,2500× neutro, 0 silencia, defaults ganho 0,8000 |
| Tampas cone "fatia de pizza" cinza-azuladas | ✅ Prata claro neutro, platô central sem ápice/setor; elemento claro do painel como nas fotos |
| Saia do seletor disco preto plano, ponteiro some | ✅ Cone facetado com volume (planos legíveis a 100% e 300%), braço ponteiro claro até a borda, posição lê nos 6 seletores |
| Símbolos WAVEFORM chunky, apóstrofos flutuando | ✅ Um ciclo por símbolo, traço fino; tri/tri-serra/serra/serra invertida (osc 3)/quadrada/pulsos distinguem-se; apóstrofos colados ao numeral |
| Rockers retângulos de UI, contorno preto duro, laranja ferrugem | ✅ Plástico acetinado sem contorno duro, degrau pela sombra da emenda, laranja amostrado `#E66130` |
| MONO/POLY/UNISON botão de UI glossy | ✅ Mesmo plástico dos rockers, sem fio de luz na base (segue sendo a única adição permitida) |
| Madeira laminada laranja, poros-confete | ⚠️→✅ no critério normal: veio zonal irregular visível a 100%, sem salpicado regular; ainda clara/quente e com pontinhos de poro a 300% (ver divergências) |
| Teclas pretas largas/chapadas, brancas com mancha bege | ✅ Pretas medidas 21–22 px de silhueta (52–53% do passo 41,5) em varredura a y=540/580, chanfradas, sem contorno interno; brancas sem coluna bege a 100% |
| KEYBOARD CONTROL fora do layout | ✅ "1"/"2" à esquerda dos rockers, título entre eles, como na frontal |
| PHONES rosca cinza, piloto LED | ✅ Aro metálico em anéis com furo e parede interna; piloto vermelho pequeno como lente, sem halo |
| Estrias das rodas regulares tipo persiana | ⚠️ Melhorado: passo irregular declarado e rodas íntegras; a 300% ainda se percebe grade fina (ver divergências) |
| Respiros OSC.3 CONTROL/FILTER MODULATION < §7.5 | ✅ Sem colisão nos crops; glifos livres das divisórias |

## Tabela item × evidência × julgamento

| Item | Evidência conferida | Julgamento |
|---|---|---|
| (a) Proporções | Layout aprovado intocado: painel ~41% da altura, faixa de madeira, teclado+rodas ~32%, cinco colunas + POWER nas proporções do §7.2; silhueta a 100% bate com a frontal de referência. Ressalva conhecida: passo de fileiras 88/102 px não uniforme (declarado desde o ciclo 2) — não perceptível como erro de identidade a 100%. | **OK** |
| (b) Knobs/escalas | Três tipos distintos a 100%: FREQUENCY disco prata dominante + anel preto estriado + ponto até a borda, escala −7…+7 ímpares; seletor tampa pequena + saia cônica facetada + braço ponteiro; contínuo tampa média + ponto branco radial, 0–10 pares, CUTOFF −4…+4, ATTACK/DECAY 200/600/1/5/10 M-SEC./SEC. Tampas prata claro sem ápice, variando por knob. Símbolos WAVEFORM de um ciclo legíveis e distintos; apóstrofos de RANGE colados. Zero colisões de serigrafia nos crops (WAVEFORM livre do título, sem "5200", OSC.3 CONTROL livre da divisória). | **OK** — os defeitos de tampa/saia/símbolo do ciclo 2 sumiram |
| (c) Switches/rodas/power/phones/LEDs/modo | Código de cores vintage: laranja modulação (5, OSC.3 CONTROL vertical), azul áudio (9, WHITE/PINK vertical), branco GLIDE/DECAY empilhados com jacks de footswitch, POWER preto vertical com piloto-lente vermelho pequeno, PHONES com aro metálico, OVERLOAD escuro à direita do EXTERNAL INPUT VOLUME ligado ao drive externo (testes: 1,7452 forte, 0,3490 baixo, responde com switch off, saída alta sozinha 0,0000). Rodas estreitas em fenda, ponto discreto (pitch centro, mod embaixo), somem nas extremidades. Rockers acetinados sem contorno duro. MONO/POLY/UNISON no mesmo plástico. Ressalvas menores: "WHITE" ~4 px fora do centro do rocker (declarado, só a 300%); ΔL do laranja OSCILLATOR MODULATION menor que os demais (degrau lê pela sombra); estrias das rodas ainda com grade fina a 300%. | **OK com ressalva menor** |
| (d) Madeira/painel/plaqueta | Madeira com veio horizontal zonal irregular (zonas claras/escuras/avermelhadas), cheeks com veio vertical e chanfro de borda, medianas dentro da faixa do dossiê; painel grafite opaco sem escovado nem "lixa" uniforme, divisórias finas, títulos na base. Plaqueta na posição/proporção certas, fundo acetinado, logo desenhado lendo "moog" com "oo" interligado, "MUSIC INC." branco legível sem risco, "minimoog" bold. Ressalvas: madeira ainda clara/quente vs. fotos vintage escuras (mas comparável à vintage clara `image-fc2a4c7f.png` e dentro da faixa); "MUSIC INC." em bold um pouco mais pesado que o original (preço declarado da legibilidade). | **OK com ressalva menor** |
| (e) Teclas | 44 teclas (26 brancas/18 pretas), sem rótulos nem feltro vermelho. Pretas 21–22 px medidos por mim (alvo §7.4: 21–23), chanfradas, topo acetinado, sem contorno interno nem banda frontal. Brancas branco-quente (`#EBE8E1`), lábio frontal, sem mancha/coluna bege a 100% — o amarelamento do ciclo 2 caiu abaixo do limiar. | **OK** |
| (f) Desgaste | A 100%: nenhum arranhão chama atenção antes dos controles. A 200–300%: microarranhões/oleosidade/poeira em plástico, baquelite, alumínio, painel, madeira e teclas — bem cuidado, sem sujeira nem caricatura, equilibrado entre materiais e determinístico (md5 idêntico entre renderizações). Ressalva: parte da textura ainda lê "gerada" de muito perto (pontinhos de poro da madeira, grade fina das rodas, grão de dither da tampa do FREQUENCY a 300% NEAREST) — perceptível só no zoom, como pede o critério, sem virar defeito a 100%. | **OK** — invisível a 100% / perceptível a 200–300% cumprido |
| (g) Som/automação/entrada/A-440/phones | 79/79 testes rodados por mim. Verificáveis fiéis: afinação 110,0000 Hz; ladder auto-oscila a 1000 Hz (canta em emphasis 0,85, não em 0,65) e perde graves (razão 0,6234); mod wheel 0 = 110 Hz exatos, máx. ~18 st pico a pico; low-note priority; pitch bend ±7 st; osc3 control off 5,83–350 Hz ignorando teclado, LO livre centro 2,73 Hz; envelopes RC (tau, release 15 ms com DECAY off); glide log; reverse saw no osc 3; pulsos 29%/15%; sem reset de fase; mixer comprime (1,4944×); contour 6,3137 oitavas; **entrada externa real** (audível RMS 0,1831 a 220 Hz, gated sem nota, switch off não entra, razão de volume 4,9995, feedback estável); **OVERLOAD pelo drive**; **A-440 440,0000 Hz através de POWER/MAIN OUTPUT e dos dois volumes**; **phones independente** (0,5000 / 1,2500 / silêncio / neutro 0,8000). Demos sãs (acima). Automação sem `skin`/`lfoRate` (grep meu: só comentários da remoção); extras só na automação com defaults fiéis. Ressalvas documentadas: incertezas P2 de fonte (LO −48 vs −60 st, pulso 29 vs 35%, tapers, glide até tau 10 s, referência do keyboard control, drift de aquecimento ausente) são escolhas registradas com evidência, não erros demonstrados. | **OK** nos verificáveis; limite de audição declarado |
| (h) Adições/faltas | Sem presets, sem folha de patch, sem skin, sem leituras digitais, sem LFO RATE nem rockers pretos do reissue — no painel e na automação. Única adição visível: MONO/POLY/UNISON em CONTROLLERS (permitida), agora em plástico do painel. Nenhuma falta estrutural: jacks GLIDE/DECAY, entrada externa, OVERLOAD, A-440 e phones presentes e funcionais. Observação fora do instrumento: `README.md` desatualizado (apontado pelo testador) — documentação, não fidelidade do plugin. | **OK** |

## Divergências menores toleradas (não reprovam na rigidez normal)

1. Madeira ainda clara/quente vs. fotos vintage escuras e pontinhos de
   poro perceptíveis como textura gerada a 300% (mediana na faixa do dossiê).
2. Passo de fileiras 88/102 px não uniforme (layout aprovado, declarado).
3. MONO/POLY/UNISON ainda lê como fileira de botões retangulares — é a
   única adição permitida, agora no mesmo plástico dos rockers.
4. Estrias das rodas com grade fina a 300%; grão de dither na tampa do
   FREQUENCY a 300% NEAREST; facetas do seletor no limiar "legível a 100%".
5. "WHITE" ~4 px fora do centro do rocker; canal B do laranja acima da
   faixa do dossiê pelo sheen (R/G na faixa, matiz correto); "MUSIC INC."
   bold mais pesado que o original.
6. Serigrafia em sans genérica, um pouco maior/mais espaçada que a vintage
   arejada — legível e sem colisão, mas é o resíduo mais "UI desenhada".
7. Incertezas sonoras P2 documentadas (LO, pulso, tapers, glide,
   referência do keyboard control, drift) — sem fonte que as feche.
8. `README.md` desatualizado em relação ao plugin entregue (documentação).

## O que está no nível (não regredir)

Proporções e colunas da foto; os três tipos de knob com tampas prata sem
cone, saia facetada e escalas fiéis sem colisão; símbolos WAVEFORM de um
ciclo; código de cores/orientações dos rockers acetinados; linhas do MIXER
ligando switch↔knob nas cinco fileiras; KEYBOARD CONTROL no layout
original; rodas estreitas com GLIDE/DECAY empilhados e jacks; plaqueta
lendo "moog / MUSIC INC. / minimoog"; madeira com veio zonal e cheeks
chanfradas; teclas 44 com pretas de 21–22 px chanfradas e brancas sem
mancha; desgaste sutil, equilibrado e determinístico; ausência de
presets/skin/LFO do reissue inclusive na automação; e o motor: modulação
pela fonte real, ladder que auto-oscila e perde graves, osc3 control off,
low-note priority, pitch bend ±7, envelopes RC, saturação emergente do
mixer, entrada externa real com OVERLOAD pelo drive, A-440 no caminho de
saída e VOLUME de phones independente — 79/79 testes e demos sãs, tudo
confirmado por medição minha, não por relato.
