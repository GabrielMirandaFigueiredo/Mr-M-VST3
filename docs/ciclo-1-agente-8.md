# Ciclo 1 — Agente 8 (JUIZ 1, rigidez normal): veredito

## VEREDITO: REPROVADO ❌ (perto, mas não idêntico a 100%)

O plugin é imediatamente reconhecível como Minimoog Model D vintage e o
motor corrigiu os P0 sonoros. Reprova no critério do juiz 1 porque restam
divergências perceptíveis a olho nu em uso normal (100%) que um conhecedor
apontaria de imediato — sobretudo as **rodas PITCH/MOD. largas demais, lendo
como sliders retangulares**, a **proporção painel/teclado** (painel ~50% da
altura contra ~40% do dossiê; teclado curto) e **colisões de serigrafia**
(símbolos de WAVEFORM sobre o título nos 3 osciladores; `OSC.3 CONTROL`
cruzando a divisória; `ON` do MAIN OUTPUT atravessado pela linha do POWER).
Nenhuma é defeito funcional (agente 7 aprovou integridade); são de fidelidade.

## Evidência conferida (o que eu mesmo inspecionei/medi)

- Screenshot `painel-ciclo1-teste.png` (1280×760) lido a 100% e em crops 3×
  gerados em `/tmp` (OSCILLATOR BANK, MIXER/MODIFIERS, CONTROLLERS, OUTPUT,
  rodas/teclas, plaqueta/madeira).
- Referências de Gabriel: `image-86e6b306.png` (frontal reissue — geometria,
  sem copiar LFO RATE/rockers pretos) e `image-fc2a4c7f.png` (vintage).
- Dossiês `docs/referencias-visuais.md` e `docs/referencias-sonoras.md`;
  registros dos agentes 1, 2, 3, 4 e 7 (pendências incluídas).
- `./build/engine_test` rodado por mim: **48/48 ok** (valores abaixo).
- Demos 01–06 medidas por mim (pico/RMS): pico 0,891 em todas; RMS
  0,1475 / 0,2454 / 0,2557 / 0,1813 / 0,1717 / 0,1820 — nenhuma silenciosa
  nem clipada. **Limite honesto: não ouço como humano**; o som foi julgado
  por especificação do dossiê, comportamento paramétrico e medições.
- Cores amostradas por mim no screenshot (mediana): faixa de madeira
  RGB(172,110,55) ≈ `#AC6E37` (dentro de `#A96A34–#C07030` do dossiê);
  painel RGB(41,44,47) ≈ `#292C2F` (grafite, levemente abaixo da faixa
  `#2E3134–#3A3D40` na área amostrada); tecla branca RGB(231,228,219)
  (branco quente, correto).

## Tabela item × evidência × ok/divergência

| Item | Evidência conferida | Julgamento |
|---|---|---|
| (a) Proporções gerais e colunas | 5 seções na ordem certa, testeira/faixa/base de madeira presentes, faixa com plaqueta ~15%. Mas painel de knobs ~50% da altura (dossiê §3.4: ~40%) e teclado ~26–27% (~30%); colunas OSCILLATOR BANK larga / OUTPUT estreita (declarado pelo agente 3 e visível: escalas do OUTPUT encostam nas divisórias). | **DIVERGÊNCIA** — silhueta mais "painel alto + teclado curto" que o instrumento; perceptível lado a lado com a frontal de referência. |
| (b) Knobs 3 tipos + escalas | Contraste seletor (tampa pequena ~37%, braço ponteiro fino) × FREQUENCY (disco prata dominante, anel preto estriado, ponto branco, escala −7…+7 ímpares) × contínuo Cosmo (tampa ~58%, ponto branco, pares 0–10; CUTOFF −4…+4; ATTACK/DECAY com M-SEC./SEC.) presente nos crops 3×; sem leituras digitais. Ressalvas: saia do seletor lê como disco plano tipo "vinil" (pouco volume cônico); estrias dos contínuos regulares demais a 300%; **símbolos superiores de WAVEFORM sobrepõem o título "WAVEFORM" nos 3 osc** (crop OSC BANK); `5` do DECAY encosta no `200` do ATTACK lendo "5200" (crop MODIFIERS); `0` do TUNE sob o rótulo TUNE. | **DIVERGÊNCIA menor→média** — tipos e escalas certos; colisões de serigrafia visíveis a 100% reprovam o acabamento. |
| (c) Switches/rodas/power/phones/LEDs | Código de cores vintage correto (laranja modulação, azul-acinzentado áudio, branco GLIDE/DECAY, preto POWER vertical com piloto vermelho); sem ponto preto; emenda central; verticais OSC.3 CONTROL e WHITE/PINK corretos; OVERLOAD escuro com aro à direita do EXTERNAL INPUT VOLUME; PHONES com aro e rótulo. **Mas as rodas são retângulos brancos largos de cantos arredondados ocupando quase toda a largura útil do painel esquerdo — leem como faders/sabonetes, não como a borda estreita de uma roda saindo de fenda** (crop rodas × frontal de referência, onde a roda é uma tira vertical estreita). GLIDE/DECAY lado a lado (original vintage: empilhados + jacks de footswitch — falta declarada). `ON` do MAIN OUTPUT cruzado pela divisória do POWER; `8`/`0` da escala do VOLUME de saída parcialmente cobertos. | **DIVERGÊNCIA (rodas = principal)** — switches ok; rodas e layout esquerdo não. |
| (d) Madeira/painel/plaqueta | Madeira no tom certo amostrado, veio horizontal calmo, acetinada; painel grafite sem escovado, serigrafia creme peso regular, títulos na base. Ressalvas: madeira **plana/laminada** a 100% (veio quase invisível, gradiente uniforme — o próprio agente 3 declarou); plaqueta 2,2:1 na posição certa, mas **grande em relação à faixa** e com "moog" em fonte genérica (o `g` e o `oo` não são o logo interligado; a 100% lê como texto, não como plaqueta Moog). | **DIVERGÊNCIA menor** — paleta ok; material e logo ainda sintéticos. |
| (e) Teclas | 44 teclas, brancas branco-quente sem rótulos de nota, pretas ~62% do comprimento, sem feltro vermelho visível. Ressalva: conjunto curto pela proporção do item (a); brancas com gradiente uniforme, variação entre teclas quase imperceptível mesmo a 300%. | **OK com ressalva** (herda o problema de proporção). |
| (f) Desgaste/realismo de materiais e plástico | A 100%: nenhum arranhão chama atenção (correto). A 300%: percebem-se microarranhões em rockers, fio de luz nas teclas pretas, tarnish em aros — mas **madeira e painel praticamente sem desgaste perceptível** e teclas brancas uniformes: o conjunto ainda lê "render limpo", não "vintage bem cuidado". Determinismo confirmado pelo agente 7 (md5 idêntico). Sem sujeira exagerada. | **DIVERGÊNCIA menor** — metade do critério (invisível a 100%) cumprida; a outra (perceptível a 200–300% em todos os materiais) só parcial. |
| (g) Som/parâmetros vs. dossiê sonoro | Testes que rodei: auto-oscilação canta a 1000 Hz com emphasis 1 (RMS 0,169), já canta em 0,85, não canta em 0,65; graves caem com emphasis (razão 0,62); mod wheel 0 = 110,0 Hz exatos (sem modulação), wheel máx. desvio enorme (média 159 Hz, ±18 st); low-note priority (grave segura, aguda assume ao soltar); pitch bend ±7 st (164,3/74,3 Hz); osc3 control off 6,7–440 Hz ignorando teclado; envelopes tau (36,8% em 1 tau; release DECAY off 15 ms); glide log (187,5 Hz em 1 tau); reverse saw no osc3; pulsos 29%/15%; sem reset de fase; mixer 3 osc = 1,49× RMS (compressão emergente); feedback external estável (pico 0,337); LO −48 st. Demos sãs (acima). Ressalvas: LED OVERLOAD reflete nível de saída, não drive do external input (declarado); incertezas documentadas (LO −48×−60, pulso 29×35%, contour 4×6,3 oitavas) são escolhas registradas, não erros. | **OK** — comportamento paramétrico fiel ao dossiê nos P0/P1; sem divergência sonora estrutural detectável por medição. |
| (h) Adições proibidas ou faltas | Painel: sem presets/folha de patch/skin; única adição visível = MONO/POLY/UNISON em CONTROLLERS (permitida, embora os botões leiam modernos). Sem LFO RATE nem rockers pretos do reissue (correto p/ vintage). **Mas na automação ainda existem `skin` (Realista/Cartoon) e `lfoRate` ("LFO Rate (unused)")** — regra do produto é "sem skin"; quem abrir a automação vê os dois (agente 7, observação 3). Faltas: jacks de footswitch GLIDE/DECAY do vintage. | **DIVERGÊNCIA menor** — painel limpo; automação ainda expõe o proibido/inexistente. |

## Lista priorizada e acionável (para o próximo ciclo)

1. **[Agente 2] Rodas PITCH/MOD.**: estreitar drasticamente (tira vertical
   estreita saindo de fenda escura, laterais sombreadas de cilindro, estrias
   na borda), como na frontal `image-86e6b306.png`; ponto de referência
   discreto. É a divergência nº 1 a 100%.
2. **[Agente 3, com 1/2] Proporções**: aproximar painel ~40–44% e teclado
   ~30% da altura (encolher knobs/escalas proporcionalmente mantendo razões
   do §1.4) e rebalancear colunas (OUTPUT mais larga) — resolve também as
   escalas espremidas do OUTPUT e dos MODIFIERS.
3. **[Agente 1] Colisões de serigrafia**: descer/afastar símbolos de
   WAVEFORM do título (3 osc); separar `5` (DECAY) de `200` (ATTACK);
   afastar `0` do TUNE do rótulo; conferir `OSC.3 CONTROL` sem cruzar a
   divisória (com agente 2) e `ON` do MAIN OUTPUT fora da linha do POWER.
4. **[Agente 3] Madeira e plaqueta**: +contraste de veio (sem escurecer a
   base) e desgaste de borda perceptível a 300%; plaqueta um pouco menor e
   logo "moog" desenhado (oo interligado), não fonte genérica.
5. **[Agentes 1/2/3] Desgaste**: completar o perceptível-a-300% em madeira,
   painel (micro-riscos em arco/oleosidade) e teclas brancas (variação
   desigual), mantendo invisível a 100% e determinístico.
6. **[Agente 2] Painel esquerdo**: GLIDE/DECAY empilhados + jacks de
   footswitch do vintage, se o item 2 liberar largura; senão, registrar
   como falta aceita.
7. **[Agente 4/editor] Automação limpa**: remover/ocultar `skin` e
   `lfoRate` da lista de parâmetros exposta (compatibilidade de estado não
   pode virar UI proibida) e ligar o LED OVERLOAD ao drive do external
   input.

## O que já está no nível (não regredir)

Layout e código de cores vintage; os 3 tipos de knob e suas escalas sem
leituras digitais; switches sem ponto e com orientações certas; paleta de
madeira/painel/teclas; ausência de presets/LFO do reissue; e o motor:
modulação pela fonte real (osc3/noise × mod wheel), filtro que auto-oscila
e perde graves, osc3 control off ±3 oitavas, low-note priority, pitch bend
±7, envelopes RC, glide log, saturação emergente do mixer e feedback
external — tudo confirmado por medição, não por relato.
