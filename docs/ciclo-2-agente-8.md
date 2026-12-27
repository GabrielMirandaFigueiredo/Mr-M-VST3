# Ciclo 2 — Agente 8 (JUIZ 1, rigidez normal): veredito

## VEREDITO: APROVADO ✅ (rigidez normal; divergências menores toleradas abaixo)

Reconhecível de imediato como Moog Minimoog Model D vintage em layout,
proporções, código de cores, knobs, switches/rodas, teclas, plaqueta e
comportamento sonoro medido. Os itens que reprovaram o ciclo 1 neste juiz
(rodas-pá, painel 50% da altura, colisões de serigrafia, `skin`/`lfoRate`
na automação) foram de fato corrigidos — conferido por mim no screenshot,
nos crops e por execução, não por relato. Restam divergências menores de
material/acabamento, documentadas na tabela; nenhuma salta aos olhos a
100% a ponto de um conhecedor apontá-la de imediato como "não é um
Minimoog", e nenhuma é estrutural. No critério mais rígido dos juízes
2/3 elas podem reprovar — aqui, não.

## Evidência conferida (o que eu mesmo inspecionei/medi)

- Screenshot `painel-ciclo2-teste.png` (1280×760) lido a 100% e em crops
  300% (PIL/NEAREST em `/tmp/j8c2/`: knobs OSC BANK, CONTROLLERS,
  MIXER/MODIFIERS, OUTPUT, rodas/jacks, teclas, plaqueta/madeira).
- Referências: `image-86e6b306.png` (frontal reissue — geometria, sem
  copiar LFO RATE/rockers pretos), `image-fc2a4c7f.png` e
  `image-e8eb9da5.png` (vintage), `image-f0151095.png` (perspectiva).
- Dossiês `docs/referencias-visuais.md` (incl. §7) e
  `docs/referencias-sonoras.md`; registros ciclo 2 agentes 1–5 e 7;
  vereditos ciclo 1 agentes 8/9/10 (itens conferidos um a um).
- `./build/engine_test` rodado por mim: **63/63 ok, exit 0**.
- Demos 01–06 medidas por mim: 48 kHz estéreo, pico 0,891 em todas,
  RMS 0,1475 / 0,2452 / 0,2557 / 0,1813 / 0,1717 / 0,1820 — nenhuma
  silenciosa nem clipada. **Limite honesto: não ouço como humano**; som
  julgado por especificação do dossiê, comportamento paramétrico e
  medição, não por audição de timbre.
- Cores amostradas por mim (mediana): madeira da faixa RGB(172,110,55)
  ≈ `#AC6E37` (faixa do dossiê `#A96A34–#C07030`); painel RGB(61,63,66)
  ≈ `#3D3F42` (grafite); tecla branca RGB(233,230,222) (branco quente).

## Tabela item × evidência × ok/divergência

| Item | Evidência conferida | Julgamento |
|---|---|---|
| (a) Proporções/colunas | Painel 312/760 = 41,1% (ciclo 1: 50%; foto §7.2: 39,7%), faixa 16,3%, teclado+rodas 32,1%, testeira 6,3%. Colunas CONTROLLERS 13,8 / OSC BANK 22,1 / MIXER 25,9 / MODIFIERS 22,1 / OUTPUT 12,2 / POWER 3,9% — alvo §7.2. Silhueta a 100% bate com a frontal de referência. | **OK** — divergência nº 2 do ciclo 1 corrigida. |
| (b) Knobs 3 tipos + escalas | FREQUENCY Ø51 disco prata dominante + anel preto fino + escala −7…+7 ímpares; seletor Ø46 tampa pequena (~37%) + braço ponteiro fino até a borda; contínuo Ø40 tampa ~58% + ponto branco radial, 0–10 pares, CUTOFF −4…+4, ATTACK/DECAY com 10/200/600/1/5/10 M-SEC./SEC. (crops 300%). Sem "vinil"/"engrenagem" do ciclo 1; tampas variam por knob (CUTOFF × EMPHASIS × VOLUME leem diferentes). **Zero colisões**: símbolos WAVEFORM livres do título nos 3 osc, sem "5200" (200 × 5 separados, ainda que justos), "0" do TUNE/CUTOFF livres, OSC.3 CONTROL sem cruzar divisória. Ressalvas menores: tampas cinza-cone mais apagadas que o prata brilhante das fotos vintage (`image-e8eb9da5`/`fc2a4c7f`) — knobs leem um pouco escuros a 100%; símbolos de waveform a 10×7 px são o limite de legibilidade (tri-serra × serra parecidos, como no original). | **OK com ressalva menor** — tipos/escalas/serigrafia certos; brilho da tampa é acabamento, não estrutura. |
| (c) Switches/rodas/power/phones/LEDs/modo | Código de cores vintage: laranja modulação (5, OSC.3 CONTROL vertical), azul áudio (9, WHITE/PINK vertical), branco GLIDE/DECAY **empilhados + jacks de footswitch** (falta do ciclo 1 suprida), POWER preto vertical com piloto vermelho pequeno sem halo, PHONES com aro fino Ø~23, OVERLOAD escuro à direita do EXTERNAL INPUT VOLUME e agora ligado ao drive do caminho externo (testes: acende 1,7452 com drive forte mesmo com switch off; saída alta sozinha = 0,0000). **Rodas**: face ~14 px em fenda ~19,5 px (ciclo 1: 32–44 px), estreitas, escurecendo nas extremidades, ponto discreto (pitch centro, mod embaixo) — não leem mais como pá/fader. Ressalvas: a 300% a face ainda é uma tira clara de extremidades retas e estrias quase invisíveis (cilindro sugerido, não convincente de perto); rockers azuis pálidos/grandes vs. teal menor das fotos vintage; MONO/POLY/UNISON (única adição permitida) ainda lê como botão moderno, embora sem emenda cruzando o texto. | **OK com ressalva menor** — divergência nº 1 do ciclo 1 (rodas) corrigida no essencial. |
| (d) Madeira/painel/plaqueta | Madeira no tom amostrado dentro da faixa, veio horizontal, cheeks verticais; painel grafite sem escovado, títulos na base, divisória horizontal de MODIFIERS fina. Plaqueta 128×60 (2,13:1) na posição/margem certas, logo **desenhado** com "oo" interligado (cruzamento visível no crop 300%), 3 linhas moog/MUSIC INC./minimoog. Ressalvas: madeira a 100% ainda lê uniforme/alaranjada tipo laminado vs. nogueira das fotos (poros/bandas só aparecem a 300%, e lá como tracinhos regulares); "MUSIC INC." cinza apagado. Declarado pelo agente 3 e confirmado por mim. | **OK com ressalva menor** — paleta/proporção/logo certos; material ainda sintético de perto. |
| (e) Teclas | 44 teclas (26 brancas/18 pretas), brancas branco-quente sem rótulos nem feltro vermelho, pretas ~62% do comprimento e silhueta ~55% do passo com chanfros (ciclo 1: 44% chapadas) — crop 300% mostra lábio frontal, fio de luz e microarranhões. Ressalva: amarelamento de um grupo de brancas à direita é perceptível a 100% como mancha creme (declarado pelo agente 3; confirmado no screenshot geral). | **OK com ressalva menor**. |
| (f) Desgaste | A 100%: nenhum arranhão chama atenção (exceto o amarelamento das teclas, acima). A 300%: microarranhões/oleosidade/poeira perceptíveis em rockers, knobs, rodas, jacks, teclas e plaqueta; madeira/painel com poros/arcos discretos. Determinístico (md5 idêntico entre snapshots, agente 7; screenshot = agente 2). Sem sujeira exagerada. | **OK** — critério invisível-a-100%/perceptível-a-300% cumprido no essencial; madeira é o material mais fraco. |
| (g) Som/parâmetros/automação/entrada externa | 63/63 testes rodados por mim. Evidências: afinação 110,0000 Hz; auto-oscilação canta a 1000 Hz (emphasis 1, RMS 0,1688), já canta em 0,85, não em 0,65; graves caem com emphasis (razão 0,6234); mod wheel 0 = 110 Hz exatos, máx. ~18 st pico a pico; low-note priority; pitch bend ±7 st (164,3/74,3 Hz); osc3 control off 5,83–350 Hz ignorando teclado, LO livre centro 2,73 Hz; envelopes em tau (36,8% em 1 tau; release DECAY off 15 ms); glide log; reverse saw osc3; pulsos 29%/15%; sem reset de fase; mixer comprime (3 osc = 1,4944× RMS); **entrada externa real**: audível com nota (RMS 0,1831, pitch 220 Hz), gated sem nota, switch off não entra, volume controla (razão 4,9995), feedback normalizado estável; contour 6,3137 oitavas com auto-osc estável no topo. Demos sãs (acima). Ressalvas menores/documentadas: A-440 ignora POWER/MAIN OUTPUT (tom audível com power off — observação do testador, conferida no código `PluginProcessor.cpp:226`); os dois VOLUME do OUTPUT compartilham o parâmetro `volume` (phones não é independente); incertezas residuais do dossiê (LO −48 vs −60 st, pulso 29 vs 35%, taper da mod wheel, glide até tau 10 s vs spec 1 s/oitava) são escolhas registradas com evidência, não erros. | **OK** — comportamento paramétrico fiel nos itens verificáveis; ressalvas são de borda/documentadas. |
| (h) Adições/faltas | Painel: sem presets, sem folha de patch, sem skin, sem LFO RATE nem rockers pretos do reissue; única adição visível = MONO/POLY/UNISON. Automação: `skin`/`lfoRate` removidos (grep meu: só restam strings na migração de estado antigo, `PluginProcessor.cpp:36–37,257`; testador executou `getParameter == nullptr` e estado antigo limpo). Extras (velocity/legato/drift/unisonDetune) só na automação, defaults fiéis. Faltas do ciclo 1 supridas: jacks GLIDE/DECAY, entrada externa, OVERLOAD pelo drive. | **OK** — regra "sem presets/skin em lugar nenhum" cumprida. |

## Divergências menores toleradas (não reprovam na rigidez normal)

1. Madeira uniforme/alaranjada a 100%, tracinhos regulares a 300% (agente 3).
2. Tampas de knob cinza-apagadas vs. prata brilhante vintage; rockers
   azuis pálidos/grandes vs. teal menor das fotos.
3. Rodas como tira clara de extremidades retas a 300% (cilindro sugerido).
4. Amarelamento de teclas perceptível a 100% à direita.
5. MONO/POLY/UNISON com leitura de botão moderno (adição permitida).
6. A-440 audível com POWER off; VOLUME de phones não independente.
7. Incertezas sonoras residuais documentadas (LO, pulso, tapers, glide).

Se um ciclo 3 for aberto por reprovação dos juízes 2/3, a ordem sugerida
é: A-440 × POWER e phones independente (comportamento), contraste de
banda da madeira sem escurecer a base, brilho das tampas, reduzir blend
do amarelamento das teclas, estreitar/escurecer laterais das rodas.

## O que está no nível (não regredir)

Proporções e colunas da foto; os 3 tipos de knob e escalas sem colisão
nem leitura digital; código de cores/orientações dos rockers; rodas
estreitas com jacks GLIDE/DECAY empilhados; plaqueta com logo desenhado;
teclas 44 com pretas chanfradas; desgaste determinístico sutil; ausência
de presets/skin/LFO do reissue inclusive na automação; motor: modulação
pela fonte real, ladder que auto-oscila e perde graves, osc3 control off,
low-note priority, pitch bend ±7, envelopes RC, saturação emergente do
mixer, entrada externa real com feedback normalizado e OVERLOAD pelo
drive — tudo confirmado por medição minha, não por relato.
