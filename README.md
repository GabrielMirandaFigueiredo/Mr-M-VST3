# Mr. M — manual do plugin

![Painel do Mr. M](docs/images/painel.svg)

O **Mr. M** é um sintetizador virtual (VST3 + standalone) inspirado nos
sintetizadores analógicos monofônicos clássicos de 3 osciladores dos anos
1970, feito do zero em C++17 + JUCE 8. O painel reproduz as proporções e
os controles do equipamento de referência (1280×760): gabinete de
madeira, Controllers, Oscillator Bank, Mixer, Modifiers (Filter +
Loudness Contour), Output, faixa de madeira com plaqueta, teclado de 44
teclas clicável, rodas de pitch/mod e jacks decorativos de footswitch.

A **única adição** ao painel original é o switch **MODE**
(Mono/Poly/Unison) em Controllers, no mesmo tamanho e plástico dos
demais switches. Não há menu de presets, folha de patch nem seletor de
visual — nem na automação da DAW. Alguns parâmetros extras (drift,
velocity, legato, detune do unison) existem só na automação, com
valores padrão fiéis ao comportamento clássico.

> Nota de nome: o projeto nasceu como estudo/clone pessoal de um
> sintetizador clássico e foi renomeado para **Mr. M** (plaqueta e
> produto) para evitar problemas de marca/copyright. Não é um produto
> oficial de nenhum fabricante.

## Sumário

- [Instalação (Windows, Linux e Mac)](#instalação-windows-linux-e-mac)
- [Início rápido: primeiro som em 1 minuto](#início-rápido-primeiro-som-em-1-minuto)
- [Tour do painel](#tour-do-painel)
  - [Controllers](#controllers)
  - [Oscillator Bank](#oscillator-bank)
  - [Mixer](#mixer)
  - [Modifiers](#modifiers)
  - [Output e Power](#output-e-power)
  - [Rodas, GLIDE/DECAY e teclado](#rodas-glidedecay-e-teclado)
- [Modulação explicada](#modulação-explicada)
- [Receitas práticas de timbre](#receitas-práticas-de-timbre)
- [MIDI e automação](#midi-e-automação)
- [Compilar do código-fonte](#compilar-do-código-fonte)
- [Estrutura do projeto](#estrutura-do-projeto)
- [Ressalvas honestas](#ressalvas-honestas)

## Instalação (Windows, Linux e Mac)

Os pacotes prontos são compilados pelo GitHub Actions a cada push.
Baixe na aba **Actions** (execução verde de **"Instaladores do Mr. M
(Windows, Linux e Mac)"**, artifacts no fim da página; o GitHub pede
login para baixar artifacts) ou, quando houver, na **Release** mais
recente do repositório.

### Windows

1. Baixe e rode **`Mr-M-Windows-Installer.exe`**. Ele instala o
   plugin em `C:\Program Files\Common Files\VST3` e o standalone em
   `C:\Program Files\Mr. M`, com desinstalador. O runtime do Visual
   C++ vai embutido, sem dependência extra.
2. Alternativa portátil: descompacte o `Mr-M-Windows.zip` e copie a
   pasta `.vst3` inteira para `C:\Program Files\Common Files\VST3`.
3. No REAPER (ou na sua DAW), reescaneie os plugins VST3
   (Options → Preferences → Plug-ins → VST → Re-scan) e insira o
   **Mr. M** numa track de instrumento. Na lista da DAW ele aparece
   como **"Mr. M"**.
4. Sem DAW: abra o standalone pelo menu Iniciar (ou o `.exe` da pasta
   descompactada) e escolha sua interface de áudio/MIDI nas opções
   de áudio dele.

### Linux (Debian/Ubuntu e portátil)

1. **`.deb`**: baixe o `Mr-M-Linux.deb` e instale com
   `sudo apt install ./Mr-M-Linux.deb`. O VST3 vai para
   `/usr/lib/vst3`, o standalone vira o comando `mr-m` (com atalho no
   menu de aplicativos) e as dependências são declaradas no pacote.
2. **Portátil**: descompacte o `Mr-M-Linux.tar.gz` e rode
   `./install.sh` dentro da pasta — instala só para o seu usuário, sem
   sudo: VST3 em `~/.vst3` e standalone em `~/.local/bin/mr-m`.
3. Reescaneie os plugins VST3 na sua DAW e insira o **Mr. M**.

### Mac (macOS)

1. Baixe o **`Mr-M-macOS.pkg`** (ou o `Mr-M-macOS.dmg`, que contém o
   mesmo `.pkg`) e siga o instalador. Ele instala o VST3 em
   `/Library/Audio/Plug-Ins/VST3`, o AU em
   `/Library/Audio/Plug-Ins/Components` e o standalone em
   `/Applications`. O binário é universal (Apple Silicon + Intel).
2. **Aviso importante:** o instalador **não é assinado nem
   notarizado** pela Apple (o projeto não tem conta Apple Developer),
   então o Gatekeeper pode bloquear a primeira abertura. Se
   acontecer: clique com o botão direito no arquivo → **Abrir**, ou
   libere em **Ajustes do Sistema → Privacidade e Segurança →
   "Abrir mesmo assim"**.
3. Reescaneie os plugins na sua DAW e insira o **Mr. M** (VST3 ou AU).

## Início rápido: primeiro som em 1 minuto

1. Insira o Mr. M numa track, arme a track para MIDI e toque uma nota.
   Ao abrir, ele já vem com um som utilizável: osciladores 1 e 2 em
   dente-de-serra ligados, filtro parcialmente aberto, modo **Mono**.
2. Gire o **CUTOFF FREQUENCY** (Modifiers) para abrir/fechar o brilho.
3. Suba o **EMPHASIS** para o filtro "cantar" perto do corte.
4. No Mixer, desligue o oscilador 2 e ouça só o 1; depois ligue os
   dois e desafine levemente o **FREQUENCY** do oscilador 2 (Oscillator
   Bank) para engordar.
5. Aperte **POLY** em MODE (Controllers) e toque um acorde; volte para
   **MONO** para baixo/lead clássico.
6. Empurre a roda **MOD** para cima com o switch **OSCILLATOR
   MODULATION** ligado (Controllers) para ouvir vibrato/modulação.

Se não sair som: confira o **POWER** (canto direito, ligado), o switch
**MAIN OUTPUT** e o **VOLUME** principal (Output), e se pelo menos um
oscilador está ligado no Mixer.

## Tour do painel

Todos os knobs contínuos usam a escala serigrafada clássica de 0 a 10
(sem leituras digitais, como no original). Switches basculantes ligam
para cima ("ON" embaixo indica a posição ligada em vários deles).

### Controllers

![Controllers](docs/images/controllers.svg)

- **TUNE** — afinação geral, ±250 cents (±2,5 semitons). Centro = A440.
- **GLIDE** (knob) — tempo de portamento entre notas, de 0 a 10 s
  (curva logarítmica, como o circuito RC original). Só atua com o
  switch **GLIDE** ligado no painel do teclado (ver abaixo).
- **MODULATION MIX** — mistura as fontes de modulação: todo para a
  esquerda = oscilador 3; todo para a direita = ruído; no meio, os
  dois. A *quantidade* de modulação vem da roda MOD (ver
  [Modulação explicada](#modulação-explicada)).
- **OSCILLATOR MODULATION** (switch laranja) — liga a modulação de
  pitch dos osciladores 1 e 2 pela fonte escolhida no MODULATION MIX.
- **MODE: MONO / POLY / UNISON** — a única adição ao painel original:
  - **MONO**: 1 voz, prioridade da nota mais grave, glide/legato —
    o comportamento clássico para baixo e lead.
  - **POLY**: até 8 vozes independentes, para acordes.
  - **UNISON**: 4 vozes da mesma nota desafinadas em leque (quantidade
    do desafino só na automação: *Unison Detune*, padrão 14 cents).
  - Trocar de modo silencia as notas que estiverem soando.

### Oscillator Bank

![Oscillator Bank](docs/images/oscillator-bank.svg)

Três osciladores idênticos em estrutura, um por fileira:

- **RANGE** (seletor) — oitava do oscilador: `LO`, `32'`, `16'`, `8'`,
  `4'`, `2'`. `8'` é a altura "normal" da tecla; cada passo muda uma
  oitava. `LO` fica 4 oitavas abaixo do `8'` e serve principalmente
  como fonte lenta de modulação (o "LFO" do original é o oscilador 3
  em LO).
- **FREQUENCY** (knob grande, só osciladores 2 e 3) — desafino fino em
  relação ao oscilador 1, ±700 cents (±7 semitons). O oscilador 1 é a
  referência e não tem esse knob. Com o **OSC.3 CONTROL** desligado, o
  FREQUENCY do oscilador 3 se expande para ±3 oitavas (ver abaixo).
- **WAVEFORM** (seletor) — forma de onda, da esquerda para a direita:
  triangular, triangular/serra, dente-de-serra, quadrada, pulso
  estreito (29%) e pulso bem estreito (15%). No oscilador 3, a segunda
  posição é **serra invertida**, como no original. Os símbolos
  serigrafados ao redor do seletor mostram cada forma.
- **OSC.3 CONTROL** (switch laranja vertical, à esquerda do RANGE do
  oscilador 3) — ligado: o oscilador 3 acompanha o teclado como os
  outros. **Desligado**: o oscilador 3 ignora o teclado e vira fonte
  livre de modulação/efeito, com o FREQUENCY expandido para ±3
  oitavas — é assim que se faz vibrato lento (RANGE em `LO`) ou sons
  metálicos/ring-mod-like via modulação rápida.

As fases dos osciladores são livres (não resetam a cada nota), como
nos circuitos analógicos.

### Mixer

![Mixer](docs/images/mixer.svg)

Cada fonte tem **VOLUME** (0–10) e switch **ON**:

- **Osciladores 1, 2 e 3** — as três fileiras da esquerda. Volumes
  altos somados saturam o mixer de forma emergente (compressão e
  harmônicos), como no original: subir tudo para 10 não é só "mais
  alto", muda o timbre.
- **EXTERNAL INPUT VOLUME** + switch — entrada de áudio externa real:
  roteie áudio da DAW para a entrada do plugin (no REAPER, envie o
  áudio de outra track para os canais de entrada da track do Mr. M) e
  ligue o switch para esse áudio passar pelo filtro e pelo envelope de
  volume, junto com os osciladores. **Sem sinal externo**, a entrada
  recebe de volta a própria saída do plugin (feedback, o truque
  clássico do cabo de saída para a entrada): subir o volume com o
  switch ligado engorda e satura o som — cuidado com realimentação
  excessiva em volumes altos.
- **OVERLOAD** (lampadinha) — acende quando o nível do caminho externo
  (depois do volume, antes do switch) passa do limiar, indicando
  saturação forte desse caminho. Não é medidor de saída.
- **NOISE VOLUME** + switch + seletor **WHITE/PINK** — gerador de
  ruído branco (brilhante) ou rosa (mais grave, -3 dB/oitava), para
  vento, percussão, sopro e como fonte de modulação.

### Modifiers

![Modifiers](docs/images/modifiers.svg)

#### Filter (fileira de cima)

Filtro passa-baixas ladder de 4 polos (24 dB/oitava) não-linear, com
saturação no laço de ressonância:

- **CUTOFF FREQUENCY** — frequência de corte, de 10 Hz a 20 kHz.
- **EMPHASIS** — ressonância. Perto do topo (≈7,8 em 10 para cima) o
  filtro **auto-oscila** e vira uma senoide pura afinável pelo cutoff.
  Como no original, ressonância alta rouba graves do sinal.
- **AMOUNT OF CONTOUR** — quanto o envelope do filtro abre o cutoff a
  cada nota (0 a ≈6,3 oitavas). Em 0, o envelope não mexe no filtro.
- **FILTER MODULATION** (switch laranja) — liga a modulação do cutoff
  pela fonte do MODULATION MIX (quantidade na roda MOD).
- **KEYBOARD CONTROL 1 e 2** (switches laranja) — quanto o cutoff
  acompanha a altura da nota: só o 1 = 1/3; só o 2 = 2/3; os dois =
  1:1 (uma oitava de cutoff por oitava de nota); nenhum = cutoff fixo.
  Essencial para baixo consistente ao longo do teclado e para a
  auto-oscilação tocar afinada.

#### Envelopes (Filter e Loudness Contour)

Dois envelopes ADS de curva exponencial (RC), um para o filtro
(fileira do meio) e um para o volume — **LOUDNESS CONTOUR** (fileira
de baixo):

- **ATTACK TIME** — tempo de subida, de 1 ms a 10 s.
- **DECAY TIME** — tempo de queda do pico até o sustain, de 4 ms a
  35 s.
- **SUSTAIN LEVEL** — nível mantido enquanto a tecla está apertada
  (0–10). No filtro, é o quanto do contour permanece aberto; no
  volume, o nível contínuo da nota.
- O **release** (soltura da tecla) é controlado pelo switch **DECAY**
  no painel do teclado: ligado, cada envelope solta na taxa do seu
  DECAY TIME; desligado, a soltura é curtíssima (≈15 ms) nos dois —
  bom para baixo percussivo e staccato.

### Output e Power

![Output](docs/images/output.svg)

- **VOLUME** (de cima) — volume principal de saída.
- **MAIN OUTPUT** (switch) — liga/desliga a saída principal.
- **A-440** (switch) — tom de referência de 440 Hz para afinar outros
  instrumentos. Ele respeita POWER, MAIN OUTPUT e o VOLUME principal:
  com qualquer um desligado/zerado, silêncio.
- **VOLUME** (de baixo) + jack **PHONES** — no equipamento original,
  esse knob atenua só o jack de fone. Como o plugin renderiza uma
  única saída, o knob gira e salva no estado, mas **não altera o áudio
  da DAW** (comportamento fiel ao original, verificado por medição).
- **POWER** (switch vertical preto + piloto vermelho) — desliga o
  instrumento inteiro, incluindo o A-440.

### Rodas, GLIDE/DECAY e teclado

![Teclado e rodas](docs/images/teclado-rodas.svg)

- **PITCH** (roda esquerda) — pitch bend de ±7 semitons, com retorno
  ao centro ao soltar (arraste com o mouse). Via MIDI, a roda do seu
  controlador faz o mesmo.
- **MOD.** (roda direita) — quantidade de modulação (0 = nada). Fica
  onde você deixar. Via MIDI é o CC1 (mod wheel).
- **GLIDE** (switch branco) — liga o portamento ajustado no knob
  GLIDE de Controllers. No modo Mono, notas ligadas (legato) deslizam
  sem redisparar os envelopes.
- **DECAY** (switch branco) — ligado: release dos envelopes segue o
  DECAY TIME de cada um; desligado: release curtíssimo.
- **Teclado de 44 teclas** (Fá a Dó, MIDI 41–84) — clicável com o
  mouse, com velocidade pela posição vertical do clique. Os jacks
  GLIDE/DECAY ao lado são decorativos (no original, entradas de
  footswitch).

## Modulação explicada

Não há LFO dedicado — como no original, quem modula é o **oscilador 3**
e/ou o **ruído**:

1. **Fonte**: MODULATION MIX (Controllers) mistura oscilador 3
   (esquerda) e ruído (direita).
2. **Destino**: OSCILLATOR MODULATION liga a modulação de pitch dos
   osciladores 1/2; FILTER MODULATION (Modifiers) liga a do cutoff.
   Podem atuar juntos.
3. **Quantidade**: roda MOD (ou CC1). Em zero, nenhuma modulação,
   mesmo com os switches ligados.
4. **Velocidade**: é a frequência do oscilador 3. Para vibrato,
   desligue o OSC.3 CONTROL, ponha o RANGE do oscilador 3 em `LO` e
   ajuste a velocidade no FREQUENCY dele. Com o oscilador 3 em faixa
   de áudio, a modulação vira efeito metálico/FM.

Dica: o oscilador 3 pode modular mesmo com o volume dele zerado no
Mixer — modular e soar são coisas independentes.

## Receitas práticas de timbre

Posições de knob na escala 0–10 do painel. Comece do estado inicial
(osc 1+2 serra ligados, Mono) e ajuste de ouvido.

### Baixo funk / Moog bass

- MODE **MONO**; GLIDE desligado; DECAY ligado.
- Osc 1: `16'`, serra, volume 8. Osc 2: `16'`, serra, volume 8,
  FREQUENCY levemente desafinado (+3 a +6 cents na automação, ou um
  toque no knob). Osc 3 desligado no Mixer.
- CUTOFF ≈ 3–4, EMPHASIS ≈ 2–3, AMOUNT OF CONTOUR ≈ 5–6.
- Filter envelope: ATTACK mínimo, DECAY ≈ 2–3 (curto), SUSTAIN ≈ 2.
- Loudness: ATTACK mínimo, DECAY ≈ 4, SUSTAIN ≈ 7–8.
- KEYBOARD CONTROL 1 ligado para o brilho acompanhar a nota.

### Lead com glide (estilo prog)

- MODE **MONO**; switch **GLIDE** ligado, knob GLIDE ≈ 2–3.
- Osc 1: `8'`, serra, volume 8. Osc 2: `8'`, quadrada ou serra,
  volume 6, leve desafino. Osc 3 fora do Mixer, modulando: OSC.3
  CONTROL desligado, RANGE `LO`, FREQUENCY ajustando vibrato ≈5–6 Hz;
  OSCILLATOR MODULATION ligado e roda MOD subindo nas notas longas.
- CUTOFF ≈ 6–7, EMPHASIS ≈ 3–4, CONTOUR ≈ 3.
- Envelopes com SUSTAIN alto (7–9) para notas sustentadas.

### Pad em Poly

- MODE **POLY** (até 8 vozes).
- Osc 1 e 2 em `8'`, serra, volumes 6–7, desafino mútuo de alguns
  cents; ou triangular para pad mais macio.
- CUTOFF ≈ 4–5, EMPHASIS ≈ 1–2, CONTOUR ≈ 2.
- Attack lento nos dois envelopes (≈3–5 na escala, segundos),
  SUSTAIN ≈ 7, DECAY ligado com decay longo para a cauda dos acordes.

### Unison gordo

- MODE **UNISON** (4 vozes desafinadas em leque; quantidade em
  *Unison Detune* na automação, padrão 14 cents — suba para 25–40
  para mais largura).
- Osc 1+2 serra em `16'` ou `8'`, volumes 7–8.
- CUTOFF ≈ 5–6, EMPHASIS ≈ 2. Ótimo para baixo de synthwave e lead
  "parede".

### Senoide / sub pela auto-oscilação do filtro

- Desligue os três osciladores e o ruído no Mixer.
- EMPHASIS no máximo (auto-oscila a partir de ≈7,8), CUTOFF ajustando
  a altura; KEYBOARD CONTROL 1+2 ligados (1:1) para tocar afinado
  pelo teclado; AMOUNT OF CONTOUR em 0.
- Toque: é uma senoide pura, ótima como sub ou flauta eletrônica.
  Misture um pouco do osc 1 em `32'` para dar corpo.

### Sujeira com feedback / entrada externa

- Sem rotear áudio externo: ligue o switch do **EXTERNAL INPUT** e
  suba o volume dele devagar (3→7). A saída realimenta a entrada,
  saturando mixer e filtro — o OVERLOAD acende quando passa do ponto.
  Baixe o VOLUME principal se começar a apitar.
- Com áudio externo roteado (guitarra, voz, outra track): osciladores
  desligados ou baixos, EXTERNAL ligado, e use CUTOFF/EMPHASIS e os
  envelopes como filtro wah/envelope controlado pelo teclado — o
  som externo só passa enquanto houver nota apertada (o loudness
  contour controla a passagem, como no original).

## MIDI e automação

**MIDI recebido:** notas (com velocidade — ver abaixo), pitch bend
(±7 semitons), CC1/mod wheel (quantidade de modulação) e all notes
off. No Mono vale a prioridade da nota mais grave e o single-trigger
em legato; no Poly, até 8 vozes com roubo da mais antiga.

**Velocidade:** por fidelidade ao original (que não tem velocity), o
padrão ignora a força da tecla. Para usar, suba *Velocity Amount* na
automação da DAW.

**Automação:** todos os controles do painel são parâmetros
automatizáveis da DAW (nomes em inglês, como serigrafado). Extras que
só existem na automação, com padrões fiéis ao original:

| Parâmetro (DAW) | Faixa | Padrão | O que faz |
|---|---|---|---|
| Analog Drift (cents) | 0–12 | 2,5 | Instabilidade lenta de afinação dos osciladores |
| Velocity Amount | 0–1 | 0 | Quanto a velocidade da tecla afeta o volume |
| Legato | on/off | on | Single-trigger + glide em notas ligadas (Mono) |
| Unison Detune (cents) | 0–50 | 14 | Largura do desafino no modo Unison |

Os demais parâmetros seguem o painel: Tune (±250 cents), Glide (s),
Modulation Mix, switches de modulação, Waveform/Range/Frequency por
oscilador (Frequency ±700 cents; com OSC.3 CONTROL desligado o osc 3
expande para ±3 oitavas), volumes e switches do Mixer, External Input
Volume (0–10), Noise Volume e White/Pink, Cutoff (10 Hz–20 kHz),
Emphasis, Amount of Contour (0–6,3 oitavas), tempos/sustain dos dois
envelopes, Keyboard Control 1/2, Filter Modulation, Volume, Phones
Volume (sem efeito na saída, ver Output), Main Output, A-440, Power e
Mode (Mono/Poly/Unison). O estado completo é salvo no projeto da DAW;
não há sistema de presets próprio.

## Compilar do código-fonte

Requisitos: CMake ≥ 3.22 e um compilador C++17. O JUCE 8.0.9 é
baixado automaticamente pelo CMake (FetchContent).

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
ctest --test-dir build          # 84 testes do motor de som
./build/render_demo demos       # regenera os WAVs de demonstração
```

Formatos gerados: VST3 + Standalone (AU também no macOS). No GitHub
Actions, `.github/workflows/build-windows.yml` entrega o zip portátil
do Windows e `.github/workflows/installers.yml` gera os instaladores
dos três sistemas (Windows `.exe` via Inno Setup, Linux `.deb` +
tar.gz, macOS `.pkg`/`.dmg` sem notarização); em tags `v*`, os
instaladores também são anexados a uma Release.

## Estrutura do projeto

```
Source/Engine.h            motor DSP puro (sem JUCE): osciladores
                           PolyBLEP, filtro ladder não-linear com
                           oversampling 4x, envelopes RC, modulação,
                           entrada externa/feedback, modos de voz
Source/PluginProcessor.*   parâmetros/automação, MIDI, estado
Source/PluginEditor.*      painel 1280x760, texturas procedurais
                           determinísticas com desgaste sutil
tests/engine_test.cpp      84 testes do motor (medições, não audição)
tools/render_demo.cpp      renderiza as demos em WAV
tools/snapshot.cpp         renderiza screenshot do painel
docs/                      dossiês de referência e relatórios de
                           validação multiagente (4 ciclos)
docs/images/               fotos do painel usadas neste manual
                           (SVG com PNG embutido)
installer/                 scripts dos instaladores (Inno Setup,
                           .deb/tar.gz do Linux, .pkg do macOS)
.github/workflows/         builds e instaladores no GitHub Actions
                           (Windows, Linux e macOS)
```

Validação: força-tarefa de 10 agentes em 4 ciclos (knobs, switches,
texturas, motor, pesquisas visual/sonora, testador e três juízes de
fidelidade com rigor crescente). Testador aprovou nos 4 ciclos
(84/84 testes); o juiz de critério máximo (+200%) ainda apontou
acabamento fino a 300% de zoom e incertezas sonoras documentadas em
`docs/ciclo-4-agente-10.md`. A comparação sonora foi feita por
especificações publicadas e medições — ninguém "ouviu" como humano; o
julgamento final de timbre é de ouvido, na DAW.

## Ressalvas honestas

- **Nome:** o produto se chama **Mr. M** (plaqueta, nome na DAW e
  arquivos). Internamente, o ID de estado salvo continua sendo o nome
  antigo do projeto, só para não quebrar estado/presets já salvos; o
  código de plugin (`Mnmg`) e o fabricante também foram mantidos.
  Ainda assim, é um clone de estudo: para vender/publicar
  comercialmente, avalie marca e a licença do JUCE para uso comercial.
- **Instaladores sem assinatura:** o do Windows não tem assinatura
  digital (o SmartScreen pode avisar na primeira execução) e o do
  macOS não é notarizado pela Apple (abertura manual na primeira
  vez, como explicado na instalação). O `.deb` é para Debian/Ubuntu
  e derivados; outras distribuições usam o tar.gz portátil.
  **Interface em tamanho fixo** 1280×760 (redimensionável fica para
  depois).
- **PHONES** não altera a saída renderizada (fiel ao original, que só
  atenua o jack de fone) e os jacks GLIDE/DECAY do painel do teclado
  são decorativos.
- **Incertezas documentadas:** alguns valores do circuito original não
  têm fonte primária conclusiva (ex.: RANGE `LO` em −48 vs −60
  semitons, largura exata do pulso, curvas dos knobs, drift de
  aquecimento). As escolhas e dúvidas estão registradas em
  `docs/referencias-sonoras.md` e nos relatórios dos ciclos.
- As fotos deste manual são screenshots reais do plugin
  (`docs/images/*.svg`, com o PNG embutido no SVG por limitação da
  rota de upload; os PNGs originais ficam na pasta local do projeto).
