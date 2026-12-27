# Ciclo 4 — Agente 4 (motor de som/parâmetros)

Arquivos alterados: `Source/Engine.h`, `Source/PluginProcessor.cpp`
(só comentários de semântica; nenhum parâmetro novo/removido),
`tests/engine_test.cpp` e **só o trecho do phones** do `README.md`
(coordenador: conferir no fechamento). `Source/PluginEditor.cpp` não
foi tocado. Build serializado com `flock` (VST3, Standalone, snapshot,
engine_test): OK. **84/84 testes** (`./build/engine_test`; eram 79 —
bloco do phones reescrito, +5 líquidos). Sem repo/push/publicação;
sem .vst3 do Windows; projeto/plugin não renomeados; plaqueta "Mr. M"
é do agente visual.

## 1. P0 — VOLUME do PHONES não afeta mais a saída principal

- **Antes (v0.6):** `ganho = principal × (phones / 0,8)` — phones em
  1,0 amplificava a saída principal em +25%, phones em 0,4 atenuava
  pela metade, phones em 0 silenciava tudo (inclusive o A-440). Era o
  P0 funcional do Juiz 3 no ciclo 3.
- **Agora:** `outputGain()` em `Engine.h` é só
  `POWER/MAIN OUTPUT ? VOLUME principal : 0`. `volumePhones` é
  deliberadamente ignorado no ganho — documentado no código com o
  porquê e o aviso de não reintroduzir como atenuador em série. A
  constante `kPhonesNeutral` foi removida (sem outros usos).
- **Semântica:** no original o VOLUME do PHONES atenua só o jack de
  fone e não mexe na saída principal. Como o plugin renderiza uma
  saída única (a principal), o parâmetro `volumePhones` continua
  existindo na automação (default 0,8, posição 8/10 igual à do
  principal), o knob gira e o valor salva/restaura no estado — mas o
  áudio renderizado independe dele: vozes, A-440 e a tomada de
  feedback (que é da saída principal) idem.
- **A-440:** segue sujeito só a POWER, MAIN OUTPUT e VOLUME principal
  (silêncio exato em cada um, 440,0000 Hz, RMS 0,1059 no máximo, pico
  0,12 no default do principal — testes mantidos). Phones em 0 **não**
  silencia mais o tom (pico medido 0,1498 com principal no máximo).
- **Estado antigo:** sem `volumePhones` ou com ele no default 0,8, o
  nível carrega idêntico ao da v0.6, sem salto (o fator antigo era
  exatamente 1,0 nesse ponto; demos nos defaults seguem bit-idênticas
  por construção, não regeneradas). Ressalva honesta: estado salvo
  com phones **fora** do default passa a soar só pelo VOLUME
  principal — ex.: phones 1,0 perde os +25% indevidos, phones 0,4
  deixa de atenuar metade. Isso não é salto acidental, é a própria
  correção pedida; preservar o nível antigo nesses casos exigiria
  reescrever o VOLUME principal na carga (mover o knob do usuário),
  o que não foi feito.

### Evidência numérica (testes novos/reescritos)

Patch limpo com feedback ligado (`extOn`, `extLevel` 0,7 — cobre a
tomada de feedback), nota sustentada de 1 s a 48 kHz, comparação
amostra a amostra contra phones em 0,8:

| Caso | Resultado |
|---|---|
| phones 0,0 vs 0,8 | max diff **0,0000** (idêntico) |
| phones 0,4 vs 0,8 | max diff **0,0000** (idêntico) |
| phones 1,0 vs 0,8 | max diff **0,0000** (idêntico) |
| phones 0,0, nota | pico 0,8079 (não silencia) |
| phones 1,0 vs 0,8 | razão RMS **1,0000** (sem +25%) |
| girar phones 0,8→0→1,0→0,4 no meio da nota | max diff **0,0000** |
| A-440 com phones 0 / 0,4 / 1,0 vs 0,8 | max diff **0,0000** |
| `outputGain` nos defaults | 0,8000 |
| `outputGain` com phones 0/0,4/0,8/1,0 | 0,8 em todos; principal 0,4 → ganho 0,4 |

## 2. Incertezas sonoras residuais — nenhuma alteração (sem fonte nova)

Revisadas contra `docs/referencias-sonoras.md` e o registro do ciclo
2 (agente 4, §4). Nenhuma tinha evidência primária nova e correção de
baixo risco; mexer seria inventar. Estado honesto de cada uma:

- **LO −48 vs −60 st:** mantido −48 (KoniSynth, modelo de circuito);
  −60 é do ATMD. Com a base do osc3 livre ancorada no observável
  (0,34/2,73/21,8 Hz em LO), o LO livre soa igual nas duas leituras;
  a diferença só aparece no LO com teclado. Sem fonte primária que
  decida — **aberto**.
- **Pulso largo 29% vs 35%:** mantido 29% (divisor da chave no
  KoniSynth, concordância do ATMD; 35% é relato de fórum). Estreito
  15% é consenso. **Aberto** só no sentido de relato divergente.
- **Contour 6,31 vs spec oficial 4 oitavas:** mantido 6,3 — aqui há
  fonte primária a favor do valor atual: o procedimento de calibração
  do service manual (§5.17) manda o contour máximo levar o filtro de
  440 Hz a ~35 kHz = log2(35000/440) ≈ 6,31 oitavas (teste no motor).
  A spec resumida de 0–4 oitavas diverge da calibração de bancada;
  vale a calibração. **Fechado com evidência**, divergência registrada.
- **Tapers dos knobs:** lista de peças mistura pots lineares/audio/
  reverse-audio sem mapear qual é qual no OCR disponível; F5 marca
  tapers como estimados. Sem mapa confiável — **aberto**.
- **Amplitudes por forma de onda:** picos iguais entre formas segue
  aproximação sem medição de unidade real; noise está dentro da faixa
  do service manual (§5.27, −5±3 dB). **Aberto**.
- **Referência absoluta do keyboard control:** tracking 1/3–2/3–1:1 é
  spec; a nota de referência (60) segue arbitrária — o service manual
  calibra o knob de cutoff (−1,1 = 440 Hz) mas não fixa nota absoluta
  de tracking. **Aberto**.
- **Glide por oitava vs tau:** modelo atual é lag RC no domínio log
  (tau até 10 s); spec vintage fala em taxa por oitava (1 ms–1 s/
  oitava, F4/ATMD) e F1 em 1 ms–10 s no total — fontes em tensão
  (RC sobre CV vs taxa constante em semitons/s). Trocar o modelo sem
  medição seria chute com risco de regressão no fraseado — **aberto**.
- **Drift de aquecimento:** ausente. O original deriva com temperatura
  (~10 min até perto do tom final), mas não há curva quantificada em
  fonte para modelar sem inventar; o drift aleatório pequeno de
  automação (default 2,5 cents) cobre a instabilidade de curto prazo
  na ordem estimada por F5. **Aberto**.
- **Vazamento da mod wheel:** não modelado, de propósito — o service
  manual (§5.37) exige "nenhuma modulação evidente" com a wheel
  embaixo; modelar o defeito contrariaria a spec de calibração.
  **Fechado como decisão documentada**, não como medição.

## 3. Extras de automação — confirmados, não removidos

`drift` (default 2,5 cents), `legato` (default ligado =
single-trigger do original), `velocity` (default 0 = desligada; o
original não tem velocity) e `unisonDetune` (default 14 cents, só
atua no modo Unison, a única adição visível) seguem só na automação,
invisíveis no painel, com defaults fiéis — agora também com teste de
defaults no motor e comentário explícito em `Engine.h`. Removê-los
quebraria estado/automação salvos sem ganho de fidelidade no default.
`skin`/`lfoRate` continuam fora (grep: só comentários de
remoção/migração no processor; estado antigo com esses IDs carrega e
os nós inertes são removidos, como no ciclo 2).

## Pendências honestas

- As incertezas do item 2 seguem abertas onde indicado; fechá-las
  pede medição de unidade real ou fonte primária nova, não ajuste às
  cegas. Comparação sonora continua por especificação/medição, sem
  audição humana.
- README: só o trecho do phones foi alterado por mim; versão e
  restante do fechamento são do coordenador.
- Demos não regeneradas: nos defaults o ganho é o mesmo valor exato
  de antes (0,8), então o áudio default não muda.
