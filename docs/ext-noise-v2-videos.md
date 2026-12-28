# External input/noise v2 — recalibrado pelos vídeos (27/12/2026)

Gabriel ouviu `depois-feedback.wav` da candidata v1 e reprovou
("Não ficou legal"), pedindo exemplos de vídeo para copiar curva de
EQ, saturação e volume do original. Candidata local v2, sem push.
Demos A/B em `demos/ext-noise-v2/` (antes = v1 rejeitada; depois = v2;
mesma frase/patch, sem normalização individual). Backup da v1 em
`.backup-ext-noise-v1-rejeitada/`.

## Vídeos de referência e o que foi copiado de cada um

- Doctor Mix, "The New Minimoog Model D In Action" (reedição;
  capítulos 5:42 Overloading, 17:14 External input):
  https://www.youtube.com/watch?v=foCy7ejg7pA
  Copiado: overload como efeito progressivo do knob, não salto de
  volume; external input como fonte do mixer antes do filtro.
- Anthony Marinelli, truque LOW -> EXT no vintage ("This one trick
  makes your basslines HIT!"):
  https://www.facebook.com/reel/1190953366464415/
  Copiado: sweet spot onde distorção e ressonância equilibram;
  bass mais punch/agressivo, não só mais alto; lâmpada como guia.
- Brad Allen Williams, guitarra no external input do vintage:
  https://www.facebook.com/reel/1879882523432747/
  Copiado: knob leva a guitarra ao overdrive com OVERLOAD acendendo;
  filtro depois molda brilho/escuridão (saturação antes do ladder).
- B&H, demo da reedição (6:39 noise, 15:04 overload interno):
  https://www.youtube.com/watch?v=9JWM7pHstqQ
  Copiado: noise como fonte plena do mixer; overload interno como
  caráter, com curso útil antes do extremo.
- Geddy Lee Model D, capítulo do External Input Volume (5:15):
  https://www.youtube.com/watch?v=H3NCBpBsz1A
  Copiado: knob com faixa musical larga antes de travar.

Relatos de donos que quantificam o que os vídeos mostram:
- Gearspace (vintage x reedição lado a lado): ext 9 no vintage com
  cabo LOW->EXT = ext 8 na reedição normalizada; acima disso "starts
  going crazy"; cabo LOW na reedição iguala 1:1 com o vintage.
  https://gearspace.com/threads/new-moog-minimoog-d-2022.1086408/page-53
- Fórum Moog: LOW->EXT escala melhor o knob (HIGH satura cedo
  demais); sweet spot = OVERLOAD piscando nos ataques; extremo pode
  fraturar em sub-harmônicos.
  https://forum.moogmusic.com/t/minimoog-model-d-overdrive-trick/9412
- Sound On Sound (Minimoog V): LOW->EXT monitorando HIGH = "slight
  but very pleasant thickening"; HIGH->EXT domina já nos volumes
  baixos. https://www.soundonsound.com/reviews/arturia-minimoog-v?amp

Ressalva honesta: não houve análise espectral do áudio dos vídeos
(sem download/transcrição); a calibração veio do comportamento
descrito/demonstrado neles + relatos quantificados acima, traduzido
para medições no nosso motor. O ouvido do Gabriel decide.

## Diagnóstico da v1 rejeitada (medido)

Patch base, nota 45, VOLUME 8: RMS 0,117 -> 0,272 em ext 5 (+7,3 dB)
e 0,376 em ext 10; 95,6% da energia nos graves em ext 5-10. Ou seja:
a v1 estava na escala da saída HIGH (domina cedo, fundamental
explodindo = boom), não na escala LOW dos vídeos.

## O que mudou na v2 (`Source/Engine.h`)

- Tomada de feedback atenuada p/ escala LOW: `kExtFeedbackAtten`
  0,92 -> 0,27 (com pré mais quente, loop líquido ~0,41x da v1).
- EQ do caminho: HP 72 -> 130 Hz (fundamental não domina o loop),
  ênfase de médios +2,5 dB @850 Hz -> +1,5 dB @650 Hz, corte de
  médios pós-clip removido, LP pós-clip 4,5 -> 7 kHz (harmônicos
  respiram; quem escurece é o ladder, como no vídeo da guitarra).
- Pré de microfone mais quente e assimétrico (ganho 2,6 -> 3,6,
  tetos +0,95/-0,68): guitarra externa satura de verdade no topo
  do knob sem mudar a curva do feedback (compensado na tomada).
- Noise inalterado (já estava nos níveis do manual: branco -5,7 dB,
  rosa -5,9 dB vs. oscilador, cores iguais).

## Medições v2 (mesma ferramenta, `tools/ext_noise_ab.cpp`)

Feedback, VOLUME 8: RMS 0,117 / 0,123 / 0,127 / 0,139 / 0,161 /
0,219 em ext 0/2/3/5/7/10 (+0,4/+0,7/+1,5/+2,8/+5,5 dB); médios
sobem de 20% p/ 46% da energia; centroide 182 -> 230 Hz; lâmpada
0,46/0,69/1,16/1,75/3,22 (pisca perto de 5, como no sweet spot).
VOLUME 6: ext 5 RMS 0,098, lâmpada 0,89 (faixa musical);
VOLUME 10 + ext 10: RMS 0,320, pico 0,796 (forte, sem travar DC).
Guitarra (senoide 0,05): RMS até 0,265 e THD 2,5% em ext 10,
lâmpada 1,31 no topo. Linha forte (0,7) segue clipando o pré
(THD 26-41%), fiel à entrada de microfone.

## Demos A/B (`demos/ext-noise-v2/`)

- `antes-feedback.wav` / `depois-feedback.wav`: ext 0/3/5/7/10.
- `antes-externo-guitarra.wav` / `depois-externo-guitarra.wav`.
- `antes-externo-voz.wav` / `depois-externo-voz.wav`.
- `antes-noise.wav` / `depois-noise.wav` (inalterado, p/ conferir).

## Testes

Checks de curva atualizados p/ o comportamento dos vídeos (2-3 só
engrossa, 5 punch sem explodir, 10 forte, lâmpada piscando perto
de 5). Suíte verde: engine_test 179/179, editor_test 219/219.
