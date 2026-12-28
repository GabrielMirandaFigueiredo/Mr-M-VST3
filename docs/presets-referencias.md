# Mr. M — presets de fábrica: referências e honestidade

Banco em [`presets-fabrica.json`](presets-fabrica.json): **130 presets**
(Bass 25, Lead 30, Keys/Pads 25, Arp/Pluck 15, Percussion 12, FX 23;
lista completa em [`presets-v2-lista.md`](presets-v2-lista.md)). Nomes evocativos, sem título de
música/artista no nome do preset; a referência vai no campo `reference`
do JSON e nesta página. **Nenhum valor é folha de patch oficial** — são
receitas desenhadas para os parâmetros reais do Mr. M
(`Source/PluginProcessor.cpp`) a partir das descrições das fontes abaixo
e das receitas do manual (`README.md`). Rodas pitch/mod não são
parâmetros: a mod wheel nasce em 0, então presets com vibrato já trazem
o osc 3 em `LO` (≈5–6 Hz via `detune3` ≈140–170, com `osc3Control`
desligado) e pedem "suba a MOD." na descrição.

Legenda de `authenticity` no JSON: `original` = som feito no instrumento
de referência (o mono analógico de 3 osciladores dos anos 70 que o Mr. M
reproduz); `original-familia` = outro instrumento da mesma família;
`original-estilo` = timbre característico do artista nesse instrumento,
sem faixa única; `aproximacao` = original feito em outro synth;
`generico` = receita clássica sem disco específico.

## O que as fontes confirmam (e o que corrigem)

- **"Lucky Man" (ELP, 1970) não é o mono portátil**: o solo é Moog
  *modular* (sistema de Mike Vickers, segundo o engenheiro Jim Scott;
  a Bob Moog Foundation confirma o modular no álbum de estreia e que o
  Minimoog só entrou depois, ex. solo de "From the Beginning", *Trilogy*,
  1972). Por isso `Lucky Lead` = aproximação e `Beginning Lead` =
  original. A receita de duas quadradas + glide vem da análise do
  Doctor Mix.
- **"Flash Light" (Parliament, 1977)**: Bernie Worrell, baixo do
  instrumento de referência — quadrada grave + serra uma oitava acima,
  contour e decay trabalhados (Doctor Mix). `Funk Lantern Bass`.
- **"Chameleon" (Herbie Hancock, 1973) é disputado**: a maioria das
  fontes (Reverb, fundação Alan R. Pearlman, Keyboard via Synth Source)
  atribui o baixo ao **ARP Odyssey**; o glossário no site oficial do
  Hancock diz que o baixo de abertura é o mono de referência. Marcado
  `aproximacao-disputado` — não afirmar como fato.
- **"Thriller" (1982)**: o ostinato de baixo é **ARP 2600** do
  programador Anthony Marinelli (PWM + serra + senoide, sem keyboard
  control p/ escurecer ao subir) — confirmado pelo próprio Marinelli.
  Já o "Monster Growl" da ponte e a marimba do outro **são** do
  instrumento de referência, também segundo Marinelli. Daí
  `Night Thrill Bass` (aproximação) vs `Monster Growl`/`Marimba Pluck`
  (originais).
- **"Axel F" (1984)**: lead = **Jupiter-8**, baixo = Moog modular 15,
  stabs = JX-3P, marimba = DX7 (MusicRadar/Roland/Wikipedia).
  `Axel Saw Lead` é aproximação do gesto, não do instrumento.
- **Pink Floyd**: a "trompa" de "Shine On You Crazy Diamond" (1975) é o
  instrumento de referência (Richard Wright); "Welcome to the Machine"
  mistura EMS VCS3 (efeitos/varreduras) com o mono — `Diamond Horn`
  original, `Machine Sweep` aproximação.
- **Stevie Wonder / funk / disco**: baixo Moog em "Boogie On Reggae
  Woman" (1974); "I Wish", "Holiday" (Madonna), "Gimme! Gimme! Gimme!"
  (ABBA), "Catherine of Aragon" (Wakeman) e o lead G-funk de Dr. Dre
  aparecem nas listas de riffs clássicos do instrumento (Doctor Mix;
  Andy Whitmore/Synthtopia, 40 sons). `Reggae Boogie`, `Birthday Wish`,
  `Holiday Pop`, `Disco Octave`, `Catherine`, `G-Funk Whistle`.
- **Kraftwerk** usou o instrumento em *Autobahn* (1974) e *The
  Man-Machine* (1978) — `Autobahn Motor Bass` (família/álbum, sem
  afirmar a faixa exata do baixo).
- **Jan Hammer / Rick Wakeman**: usuários clássicos do instrumento
  (Hammer, bends tipo guitarra; Wakeman, cinco unidades no palco) —
  presets de estilo, não de faixa.
- **"Tom Sawyer" (Rush) e "Birdland" (Weather Report)**: originais em
  Oberheim e ARP 2600 respectivamente — aproximações de caráter,
  marcadas como tal.
- **Receitas genéricas** (brass, strings, sub por auto-oscilação,
  vento, laser, feedback saída→entrada, modulação em áudio): Sound On
  Sound *Synth Secrets* (brass no instrumento de referência), manual do
  Mr. M e prática clássica de sound charts (Tom Rhea, 1974, citado nas
  fontes). Strings de verdade eram máquinas dedicadas (ARP String
  Ensemble) — `String Machine Pad` é aproximação e sem chorus externo
  soa mais seco.

## Fontes

- Doctor Mix — 7 riffs clássicos com receitas (Lucky Man, Flash Light,
  Holiday, Dr. Dre, Pink Floyd, Michael Jackson):
  https://doctormix.com/blog/7-untouchable-minimoog-riffs
- Bob Moog Foundation — Keith Emerson e o modular (Lucky Man,
  From the Beginning):
  https://moogfoundation.org/thom-holmes-keith-emerson-an-appreciation-of-his-moog-musicianship/
- Jim Scott (engenheiro R.A. Moog) — o modular de Vickers em Lucky Man:
  https://www.synthforbreakfast.nl/jim-scott-design-engineer-for-r-a-moog-inc/
- Anthony Marinelli / análise Thriller — baixo ARP 2600, growl e marimba
  no instrumento de referência: https://www.youtube.com/watch?v=XwLB62BYkSQ
  e https://www.synthforbreakfast.nl/recreating-the-sounds-of-thriller/?utm_source=rss&utm_medium=rss&utm_campaign=recreating-the-sounds-of-thriller
- Axel F — Jupiter-8 lead, Moog modular 15 baixo:
  https://www.musicradar.com/news/harold-faltermeyer-axel-f-beverly-hills-cop
  e https://articles.roland.com/axel-f-by-harold-faltermeyer/
- Chameleon — Odyssey (maioria) vs glossário oficial do Hancock:
  https://reverb.com/news/the-gear-of-classic-herbie-hancock-albums ,
  https://alanrpearlmanfoundation.org/about/ ,
  https://www.herbiehancock.com/2016/09/14/herbie-hancocks-electronic-instrument-glossary/ ,
  https://thesynthsource.com/chameleon-story/
- Pink Floyd — Shine On (horn) e Welcome to the Machine (VCS3+mono):
  https://sparebricks.fikat.org/sbzine28/features.html
- História/usuários (Wakeman, Hammer, Stevie, Kraftwerk, Worrell):
  https://synthesis.guru/en/articles/minimoog/
- 40 sons clássicos no instrumento (Whitmore/Synthtopia):
  https://www.synthtopia.com/content/2024/06/23/40-famous-synth-sounds-on-a-vintage-minimoog-a-minimoog-reissue/
- Brass no instrumento de referência (Sound On Sound):
  https://www.soundonsound.com/techniques/brass-synthesis-minimoog

## Ressalvas

1. Valores de knob são desenho nosso, não transcrição de patch sheet —
   ajustar de ouvido na DAW (ninguém ouviu estes presets renderizados;
   níveis foram mantidos conservadores, volume 0,6–0,8, p/ evitar
   clipping, mas isso é inferência, não medição).
2. Efeitos de disco (reverb, chorus, compressão, dobra de baixo elétrico)
   não estão nos presets — ex. Lucky Man e strings pedem reverb/chorus
   externos.
3. Presets `aproximacao` reproduzem o gesto/carater; o filtro e os
   osciladores do instrumento original (ARP, Jupiter, Oberheim, VCS3)
   têm outra assinatura.
