# Mr. M — manual do plugin

<p align="center"><img src="docs/logo/logo-opcao1.svg?v=2" width="180" alt="Yaguareté Audio"></p>

<p align="center">
  <a href="https://gabrielmirandafigueiredo.github.io/Mr-M-VST3/"><img src="https://img.shields.io/badge/%E2%AC%87%EF%B8%8F_DOWNLOAD-Mr._M_v0.7.4-e07b2a?style=for-the-badge" alt="Download" height="48"></a>
</p>

<p align="center"><b><a href="https://gabrielmirandafigueiredo.github.io/Mr-M-VST3/">⬇️ Baixar o Mr. M (Windows, Linux e Mac)</a></b></p>

![Painel do Mr. M](docs/images/painel.svg)

O **Mr. M**, da **Yaguareté Audio**, é um sintetizador virtual
(VST3 + standalone) inspirado nos
sintetizadores analógicos monofônicos clássicos de 3 osciladores dos anos
1970, feito do zero em C++17 + JUCE 8. O painel reproduz as proporções e
os controles do equipamento de referência: gabinete de nogueira em
perspectiva leve vista de cima, Controllers, Oscillator Bank, Mixer,
Modifiers (Filter + Loudness Contour), Output, faixa de madeira com
plaqueta **Mr. M** (com a versão gravada embaixo do nome), teclado de
44 teclas clicável, rodas de pitch/mod assentadas na cavidade em
perspectiva e jacks decorativos (footswitch e PHONES). A cena tem
iluminação intencional de estúdio anos 70: chave quente de
cima-esquerda, sombras curtas para baixo-direita e poça de luz no
fundo, sem lavar a serigrafia. A janela é **redimensionável** (arraste o canto, proporção
fixa, de 0,65× a 1,6× do tamanho padrão 1280×860; o tamanho fica salvo
no estado do plugin).

As adições ao painel original são o switch **MODE** (Mono/Poly/Unison)
em Controllers, no mesmo tamanho e plástico dos demais switches, o
knob **REVERB** de mola em Output (no lugar do VOLUME do PHONES, que
era decorativo; o jack PHONES continua decorativo ao lado dele) e a
**barra superior discreta** de presets + **Check for Updates** (ver
[Presets](#presets) e [Atualizações](#atualizações-check-for-updates)).
Não há folha de patch nem seletor de visual. Alguns parâmetros extras (drift,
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
- [Presets](#presets)
- [Atualizações (Check for Updates)](#atualizações-check-for-updates)
- [Modulação explicada](#modulação-explicada)
- [Receitas práticas de timbre](#receitas-práticas-de-timbre)
- [MIDI e automação](#midi-e-automação)
- [Compilar do código-fonte](#compilar-do-código-fonte)
- [Estrutura do projeto](#estrutura-do-projeto)
- [Contribuições](#contribuições)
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
(sem leituras digitais, como no original). Os switches são chaves
gangorra: a ponta levantada aponta para o rótulo da posição
selecionada — nos horizontais, ON é a ponta direita levantada; no
OSC.3 CONTROL e no POWER (verticais, "ON" serigrafado embaixo), ON é
a ponta inferior levantada; no WHITE/PINK, WHITE é a superior e
PINK a inferior. A crista deslocada e a sombra sob a ponta levantada
denunciam o estado num relance.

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
- **MODE: MONO / POLY / UNISON** — adição ao painel original (a outra
  é o REVERB de mola, em Output):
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
- **EXTERNAL INPUT VOLUME** + switch — entrada de áudio externa real,
  com pré-amplificador de ganho alto que satura (como o original). O
  switch **nasce ligado com o volume em 0**: o som inicial não muda e
  girar o knob funciona de cara. Com o switch desligado, o knob não
  faz nada no áudio (só mexe na lâmpada OVERLOAD) — se "não acontece
  nada", confira o switch. Roteie áudio da DAW para a entrada do
  plugin (no REAPER, envie o áudio de outra track para os canais de
  entrada da track do Mr. M) para esse áudio passar pelo filtro e pelo
  envelope de volume, junto com os osciladores: em 1–3 ele entra
  limpo, de 3 para cima o pré de microfone satura progressivamente
  (clip assimétrico, com empurrão de médios, como um overdrive) e em
  10 está bem distorcido. **Sem sinal externo**, a entrada recebe de
  volta a própria saída do plugin na escala da saída LOW (feedback, o
  truque clássico do cabo de saída para a entrada, como demonstrado
  nos vídeos do equipamento original): o overload é progressivo, sem
  salto de volume — 3 = encorpa um pouco, 5 = saturação clara com a
  lâmpada piscando nos ataques, 7–10 = grito controlado, podendo
  auto-sustentar com o filtro aberto. Com o VOLUME principal até ~6 a
  faixa fica musical; acima disso o extremo trava mais cedo.
- **OVERLOAD** (lampadinha) — acende quando o nível do caminho externo
  (depois do volume, antes do switch) passa do limiar, indicando que
  o pré-amplificador está entrando em saturação. Suba o volume até ela
  piscar nos picos para achar o ponto de sujeira. Não é medidor de
  saída.
- **NOISE VOLUME** + switch + seletor **WHITE/PINK** — gerador de
  ruído branco (brilhante) ou rosa (mais grave, -3 dB/oitava), nos
  níveis do manual de serviço do original (branco e rosa no mesmo
  nível, cerca de 6 dB abaixo de um oscilador em 10/10), para vento,
  percussão, sopro e como fonte de modulação (na modulação, WHITE
  usa rosa e PINK usa o ruído vermelho, como no circuito original).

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
- **REVERB** (knob de baixo) — reverb de mola tipo tanque de
  amplificador (4 molas, drip/chirp metálico natural nos ataques,
  cauda longa de ~3,5–4 s), adição do Mr. M no lugar do VOLUME do
  PHONES do original.
  Em **0 é bypass exato** (padrão: som idêntico ao de antes do
  reverb, amostra a amostra); suba para ambiência discreta (3–5 na
  escala) ou efeito cheio (8–10). O retorno soma sem abaixar o seco,
  como o pot de retorno de um tanque; POWER/MAIN OUTPUT desligados
  silenciam também a cauda. Muitos presets de fábrica já trazem o
  reverb aberto na medida do som; estados antigos (de quando o knob
  era o VOLUME do PHONES) carregam com reverb em 0. O jack **PHONES**
  ao lado continua decorativo, como os jacks de footswitch: não
  altera a saída renderizada.
- **POWER** (switch vertical preto + piloto vermelho) — desliga o
  instrumento inteiro, incluindo o A-440.

### Rodas, GLIDE/DECAY e teclado

![Teclado e rodas](docs/images/teclado-rodas.svg)

- As rodas assentam na cavidade em perspectiva do painel esquerdo
  (eixo inclinado casando com a fenda, estrias horizontais); o ponto
  escuro de referência viaja pela face seguindo essa inclinação, e
  o clique acompanha a faixa inclinada da fenda.
- **PITCH** (roda esquerda) — pitch bend de ±7 semitons, com retorno
  ao centro ao soltar (arraste com o mouse; a rodinha do mouse não mexe
  nela, para o bend não ficar preso fora do centro). Via MIDI, a roda
  do seu controlador faz o mesmo — e a roda da tela acompanha o
  controlador (estado único: vale o último que mexeu, mouse ou MIDI).
- **MOD.** (roda direita) — quantidade de modulação (0 = nada). Fica
  onde você deixar; **duplo clique zera**. Via MIDI é o CC1 (mod
  wheel), também refletido na tela.
- **GLIDE** (switch branco) — liga o portamento ajustado no knob
  GLIDE de Controllers. No modo Mono, notas ligadas (legato) deslizam
  sem redisparar os envelopes.
- **DECAY** (switch branco) — ligado: release dos envelopes segue o
  DECAY TIME de cada um; desligado: release curtíssimo.
- **Teclado de 44 teclas** (Fá a Dó, MIDI 41–84) — clicável com o
  mouse, com velocidade fixa e previsível (máxima). Os jacks
  GLIDE/DECAY ao lado são decorativos (no original, entradas de
  footswitch).

## Presets

A barra no topo da janela é o sistema de presets (igual no VST3 e no
standalone):

- **`<` / `>`** — preset anterior/próximo.
- **Nome do preset** — clique para escolher por categoria (Bass, Lead,
  Keys/Pads, Arp/Pluck, Percussion, FX e **Meus presets**). Passar o mouse mostra a referência
  e a descrição do preset atual. Se você mexer em qualquer knob depois
  de carregar, o nome ganha um **`*`** (modificado, ainda não salvo).
- **Salvar** — salva o som atual como preset seu, com o nome que você
  der. Salvar com o nome de um preset seu já existente sobrescreve
  aquele arquivo.
- **Excluir** — apaga o preset seu atual (presets de fábrica não podem
  ser excluídos; o som continua tocando).
- **Exportar / Importar** — arquivo `.mrmpreset` (JSON legível, também
  aceita `.json`) para compartilhar ou fazer backup. Importar adiciona
  o preset à sua lista (nome repetido ganha sufixo, sem sobrescrever).

Os presets seus ficam na pasta de dados do usuário, fora do projeto da
DAW, e persistem entre sessões: Windows `%APPDATA%\MrM\Presets`, macOS
`~/Library/Application Support/MrM/Presets`, Linux `~/.config/MrM/Presets`.
O estado salvo no projeto da DAW continua guardando os parâmetros (e o
nome do preset atual e o tamanho da janela), como antes. Trocar de
preset com nota soando não corta o som: os valores novos valem já no
bloco seguinte. As rodas pitch/mod **não** fazem parte do preset (não
são parâmetros): presets com vibrato já vêm com o oscilador 3 pronto em
`LO` e pedem para você subir a roda **MOD.**

### Presets de fábrica (130)

**130 presets** em seis categorias — **Bass** (25), **Lead** (30),
**Keys/Pads** (25), **Arp/Pluck** (15), **Percussion** (12) e **FX**
(23) — receitas desenhadas para os parâmetros do Mr. M a partir de
sons clássicos de discos e receitas de síntese (Moroder, Gary Numan,
Stevie Wonder, Jarre, Kraftwerk, Genesis, Wendy Carlos e outros),
usando Poly/Unison, reverb de mola, feedback/external e noise onde o
som pede. Nenhum valor é folha de patch oficial e efeitos de disco
(chorus, compressão) não estão incluídos. Lista completa, com
referência e descrição de cada preset, em
[`docs/presets-v2-lista.md`](docs/presets-v2-lista.md); detalhes e
fontes em [`docs/presets-referencias.md`](docs/presets-referencias.md);
o banco editável é [`docs/presets-fabrica.json`](docs/presets-fabrica.json)
(embutido no binário na compilação).

## Atualizações (Check for Updates)

O botão **Check for Updates**, no canto direito da barra superior,
verifica — **só quando você clica**, sem nenhuma checagem automática em
segundo plano — se há uma release mais nova no GitHub. Se houver, ele
mostra a versão nova e um resumo das novidades e pergunta antes de
qualquer coisa: só com a sua confirmação ele baixa o instalador do seu
sistema (Windows `.exe`, macOS `.pkg`, Linux `.deb`), sempre do
repositório oficial via HTTPS, com barra de progresso, e abre o
instalador (o Windows pede confirmação de administrador/UAC, o macOS
abre o instalador do sistema e o Linux o gerenciador de pacotes, que
pede sua senha). Ao final: feche a DAW para concluir a instalação e
reabra o plugin para aplicar a atualização. Sem conexão, ele apenas
avisa — nada é baixado nem alterado. A versão instalada está gravada na
plaqueta, embaixo de "Mr. M".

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

- Sem rotear áudio externo: o switch do **EXTERNAL INPUT** já nasce
  ligado (volume em 0); segure uma nota grave e suba o volume dele
  devagar (3→5→7→10). A saída realimenta a entrada, saturando o pré,
  o mixer e o filtro — o som encorpa, escurece e ganha corpo, e o
  OVERLOAD pisca a partir de ~4–5. Em 10, com o filtro aberto, pode
  auto-sustentar/guitarrear; baixe o VOLUME principal ou o próprio
  EXTERNAL INPUT se passar do ponto.
- Com áudio externo roteado (guitarra, voz, outra track): osciladores
  desligados ou baixos, EXTERNAL ligado, e use CUTOFF/EMPHASIS e os
  envelopes como filtro wah/envelope controlado pelo teclado — o
  som externo só passa enquanto houver nota apertada (o loudness
  contour controla a passagem, como no original).

## MIDI e automação

**MIDI Learn (v0.7.4):** clique com o **botão direito em qualquer
controle do painel** → *MIDI Learn* → mexa um knob/fader do seu
controlador: aquele CC passa a comandar o parâmetro. O botão
**Settings** na barra superior mostra e edita todos os CCs
atribuídos (digite o número, *Learn* ou *Clear* por parâmetro).
CC64/CC120/CC121/CC123 são reservados (sustain/all sound off/reset/
all notes off) e não podem ser aprendidos; o mapa fica salvo no
projeto da DAW, não nos presets.

**Settings (v0.7.4):** pitch bend range (0–24 semitons, padrão ±7),
velocity on/off + quantidade + curva (Linear/Soft/Hard), master tune
A4 (415,3–466,2 Hz, padrão 440), qualidade High 4×/Eco 2× (Eco usa
metade do oversampling, para CPU fraca), detune do Unison ao vivo e
output gain (−24 a +12 dB, trim final depois do reverb). São ajustes
do músico: não entram nos presets nem mudam ao trocar de preset.
Na barra há também o botão **Donate** (Pix/Revolut) para apoiar a
Yaguareté Audio.

**MIDI recebido:** notas (com velocidade — ver abaixo), pitch bend
(range nos Settings, padrão ±7 semitons), CC1/mod wheel (quantidade de modulação), **CC64 (pedal
de sustain)**, CC120 (all sound off), CC121 (reset controllers: zera
bend/mod e solta o pedal) e CC123 (all notes off). As rodas da tela
acompanham o controlador (estado único mouse+MIDI). No Mono vale a
prioridade da nota mais grave e o single-trigger em legato; no Poly,
até 8 vozes com roubo da mais antiga.

**Ruído (Mixer):** para ouvir o ruído é preciso ligar o switch **ON**
do NOISE **e** subir o **NOISE VOLUME**; o rocker vertical escolhe
**WHITE** (metade de cima saliente) ou **PINK** (metade de baixo).

**Velocidade:** por fidelidade ao original (que não tem velocity), o
padrão ignora a força da tecla. Para usar, suba *Velocity Amount* na
automação da DAW.

**Automação:** todos os knobs e switches do painel são parâmetros
automatizáveis da DAW (nomes em inglês, como serigrafado) — a exceção
são as rodas pitch/mod, que são performance MIDI (pitch bend/CC1), não
parâmetros. Segurar **Shift** ao arrastar um knob faz ajuste fino.
Extras que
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
envelopes, Keyboard Control 1/2, Filter Modulation, Volume, Reverb
(0–1, padrão 0 = bypass; ver Output), Main Output, A-440, Power e
Mode (Mono/Poly/Unison). O estado completo (parâmetros, nome do preset
atual e tamanho da janela) é salvo no projeto da DAW; presets próprios
ficam na pasta do usuário (ver [Presets](#presets)).

## Compilar do código-fonte

Requisitos: CMake ≥ 3.22 e um compilador C++17. O JUCE 8.0.9 é
baixado automaticamente pelo CMake (FetchContent).

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
xvfb-run ctest --test-dir build # motor (170) + interface (editor precisa de display)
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
Source/PluginEditor.*      painel em perspectiva simulada, barra de
                           presets, check for updates, janela
                           redimensionável, texturas procedurais
Source/FactoryPresets.h    banco de fábrica embutido (gerado de
                           docs/presets-fabrica.json por
                           tools/generate_factory_presets.py)
Source/Presets.h           presets de fábrica/usuário (JSON)
Source/UpdateChecker.h     lógica do check for updates (testável)
tests/engine_test.cpp      170 testes do motor (medições, não audição)
tests/editor_test.cpp      presets renderizados, update checker,
                           escala/hit-test, rodas, gangorra, reverb
tools/render_demo.cpp      renderiza as demos em WAV
tools/snapshot.cpp         renderiza screenshot do painel
docs/                      dossiês de referência e relatórios de
                           validação multiagente (ciclos 1-5)
docs/images/               fotos do painel usadas neste manual
                           (SVG com PNG embutido)
installer/                 scripts dos instaladores (Inno Setup,
                           .deb/tar.gz do Linux, .pkg do macOS)
.github/workflows/         builds e instaladores no GitHub Actions
                           (Windows, Linux e macOS)
```

Validação: força-tarefa de 10 agentes em ciclos (knobs, switches
gangorra, rodas em perspectiva, iluminação, reverb de mola, ícone e
fabricante no ciclo 5; texturas, motor, pesquisas visual/sonora,
testador e três juízes de fidelidade com rigor crescente). O juiz de
critério máximo (+200%) ainda apontou
acabamento fino a 300% de zoom e incertezas sonoras documentadas em
`docs/ciclo-4-agente-10.md`. A comparação sonora foi feita por
especificações publicadas e medições — ninguém "ouviu" como humano; o
julgamento final de timbre é de ouvido, na DAW.

## Contribuições

Qualquer pessoa pode propor melhorias ao Mr. M:

- **Sugestões e problemas** — abra uma
  [issue](https://github.com/GabrielMirandaFigueiredo/Mr-M-VST3/issues/new/choose)
  (há modelos para sugestão de melhoria e relato de bug).
- **Código** — envie um
  [pull request](https://github.com/GabrielMirandaFigueiredo/Mr-M-VST3/pulls);
  ele só entra no projeto depois de revisado e aprovado pelo mantenedor.

Se o Mr. M te ajudou a fazer música, considere apoiar o desenvolvimento —
cada contribuição ajuda a manter os plugins da Yaguareté Audio gratuitos.

**Fora do Brasil? Apoie via Revolut** (dólar e outras moedas — o valor e a
moeda você escolhe na tela da Revolut):

<p align="center">
  <a href="https://revolut.me/gabrielmfigueiredo"><img src="https://img.shields.io/badge/Revolut-Doar-191c1f?style=for-the-badge&amp;logo=revolut&amp;logoColor=white" alt="Doar via Revolut" height="40"></a>
</p>

<p align="center"><img src="docs/images/revolut-qr.svg" width="200" alt="QR code Revolut para apoiar a Yaguareté Audio"></p>

**Do Brasil? Apoie via Pix** — escaneie o QR code ou use o Pix copia e cola:

<p align="center"><img src="docs/images/pix-qr.svg" width="200" alt="QR code Pix para apoiar a Yaguareté Audio"></p>

```
00020126580014BR.GOV.BCB.PIX0136cb772a46-046a-4ef5-b193-8740e7a0aba25204000053039865802BR5925Gabriel Miranda Figueired6009SAO PAULO621405102S5ACghTRP63045F11
```


## Ressalvas honestas

- **Nome e fabricante:** o produto se chama **Mr. M** (plaqueta, nome
  na DAW e arquivos), da **Yaguareté Audio** (fabricante exibido na
  DAW). Internamente, o ID de estado salvo continua sendo o nome
  antigo do projeto e os códigos de fabricante/plugin (`Gabr`/`Mnmg`)
  foram mantidos, só para não quebrar estado/presets/projetos já
  salvos — projeto antigo carrega normalmente; só o agrupamento por
  fabricante na DAW passa a mostrar o nome novo.
  Ainda assim, é um clone de estudo: para vender/publicar
  comercialmente, avalie marca e a licença do JUCE para uso comercial.
- **Instaladores sem assinatura:** o do Windows não tem assinatura
  digital (o SmartScreen pode avisar na primeira execução) e o do
  macOS não é notarizado pela Apple (abertura manual na primeira
  vez, como explicado na instalação). O `.deb` é para Debian/Ubuntu
  e derivados; outras distribuições usam o tar.gz portátil.
- O jack **PHONES** e os jacks GLIDE/DECAY do painel do teclado são
  decorativos e não alteram a saída renderizada; quem atua no áudio
  ao lado do PHONES é o knob **REVERB** de mola (adição do Mr. M,
  padrão 0 = bypass).
- **Incertezas documentadas:** alguns valores do circuito original não
  têm fonte primária conclusiva (ex.: RANGE `LO` em −48 vs −60
  semitons, largura exata do pulso, curvas dos knobs, drift de
  aquecimento). As escolhas e dúvidas estão registradas em
  `docs/referencias-sonoras.md` e nos relatórios dos ciclos.
- As fotos deste manual são screenshots reais do plugin
  (`docs/images/*.svg`, com o PNG embutido no SVG por limitação da
  rota de upload; os PNGs originais ficam na pasta local do projeto).
