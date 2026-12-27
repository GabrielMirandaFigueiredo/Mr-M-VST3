# Ciclo 3 — Agente 4 (motor de som e parâmetros)

Arquivos alterados: `Source/Engine.h`, `Source/PluginProcessor.cpp`,
`Source/PluginProcessor.h`, `tests/engine_test.cpp` e **uma linha** do
`Source/PluginEditor.cpp` (ligação do knob de phones). Build completo OK
(VST3, Standalone, snapshot, engine_test, render_demo); **79/79 testes**
(`./build/engine_test`; eram 63 — 16 novos). Sem repo/push; sem
presets/skin; única adição segue MONO/POLY/UNISON.

Itens dos juízes 2 e 3 (ciclo 2) tratados: A-440 fora do caminho de
saída, dois VOLUME do OUTPUT girando juntos, espelho legado
`outputLevel`. Incertezas P2: sem mexida (item 4).

## 1. A-440 através de POWER, MAIN OUTPUT e volumes

- O seno **saiu do processor** (era soma fixa de 0,12 depois do motor,
  soando com o instrumento desligado) e entrou no motor, no caminho de
  saída: o mesmo ganho único das vozes (`outputGain()` em `Engine.h`)
  vale para o tom. POWER off, MAIN OUTPUT off, volume principal 0 ou
  phones 0 ⇒ silêncio exato, inclusive com o A-440 ligado.
- **Nível relativo escolhido** (`kA440Level = 0,15`): pico de 0,15 com
  o ganho de saída em 1,0 (principal no máximo, phones no neutro). Nos
  defaults (principal 0,8, phones neutro) o pico é **0,12 — o mesmo
  nível da soma fixa antiga**, só que agora seguindo os controles:
  metade do volume principal = metade do tom (razão medida 2,0000).
- Ganho do tom suavizado (tau ~5 ms) para o switch não clicar; a fase
  corre sempre (oscilador de referência livre atrás do switch). O tom
  entra antes do teto suave e da tomada de feedback (é sinal do jack
  de saída, como no original).
- `Params` ganhou os campos crus da seção OUTPUT (`volumePhones`,
  `mainOn`, `powerOn`, `a440On`); o processor só repassa os parâmetros,
  quem combina é o motor — por isso tudo é testável sem JUCE.

Testes novos (motor): POWER off = silêncio com A-440 on (pico 0,0000);
MAIN OUTPUT off = silêncio; volume principal 0 = silêncio; phones 0 =
silêncio; switch off sem nota = silêncio; volume alto = tom presente a
**440,0000 Hz** medidos, RMS 0,1059 (= 0,15/√2); defaults RMS 0,0847
(pico 0,12); nível segue o volume (razão 2,0000); desligar o POWER com
o tom soando silencia (RMS da cauda 0,0000); POWER off também silencia
nota segurada.

## 2. VOLUME do PHONES independente

- Novo parâmetro APVTS **`volumePhones`** ("Phones Volume", 0–1,
  **default 0,8, igual ao default do principal** — os dois knobs nascem
  na mesma posição, 8/10). Total: 48 parâmetros de automação.
- Editor: só a ligação mudou —
  `phonesKnob = &addKnob("volumePhones", "VOLUME")`. Girar um VOLUME
  não gira mais o outro (antes os dois dividiam `volume`, inclusive no
  `knobById`, onde o segundo sobrescrevia o primeiro).
- **Semântica escolhida** (documentada em `Engine.h`,
  `kPhonesNeutral = 0,8`): no original o phones é atenuador só do jack
  de fone; o plugin tem uma saída só, então ele vira um **segundo
  atenuador em série** com o principal, normalizado no ponto neutro:
  `ganho = principal × (phones / 0,8)`, com POWER/MAIN OUTPUT zerando
  tudo. Phones em 0,8 = fator 1,0 (nenhum nível muda); abaixo atenua
  até o silêncio; em 1,0 dá +25% sobre o neutro, antes do teto suave.
  O A-440 passa pelos dois volumes, como o resto da saída.
- **Migração de estado**: estado antigo sem `volumePhones` carrega com
  o default neutro 0,8 — nível idêntico ao de antes, sem salto.
  Verificado em teste de integração temporário (fora do projeto,
  removido): defaults 0,8/0,8, parâmetros distintos, mexer num não mexe
  no outro, salvar/restaurar preserva os dois separados, estado antigo
  (volume 0,5, sem phones) carrega com phones 0,8; e pelo
  `processBlock`: A-440 audível RMS 0,1059, POWER off / MAIN off /
  phones 0 silenciam. **11/11 ok.**
- Testes novos (motor): phones 0,4 atenua metade (razão RMS 0,5000),
  phones 1,0 = 1,2500× o neutro, phones 0 silencia mesmo com principal
  alto, ganho nos defaults = 0,8 exato, fatores independentes no ganho.
- Efeito colateral visual (para os agentes visuais): a semente de
  desgaste do knob de phones vem do id, então o desenho dele mudou um
  pouco — diff do snapshot contra `painel-ciclo2-teste.png` restrito ao
  bbox do knob de phones (x 1069–1123, y 250–304; 1.435 px), posição
  idêntica. O flag `wellUsed` do editor testa `id == "volume"`, então
  não se aplica mais ao phones; não mexi (só a ligação era minha).

## 3. Espelho legado `outputLevel` removido

Editor já lia `overloadLevel > 1,0` (ciclo 2); grep confirmou zero
usos restantes. Removidos o campo no `.h`, a escrita no `.cpp` e os
comentários de migração. Também saiu o `a440Phase` morto do processor.

## 4. Incertezas P2 — residual documentado, sem mexida

Nenhuma fonte nova rápida e segura além das já levantadas no ciclo 2
(service manual, KoniSynth, ATMD, Synthfool); no ciclo final, não
arrisquei regressão. Seguem abertas, como registradas em
`ciclo-2-agente-4.md` §4: LO −48 st (KoniSynth) vs −60 (ATMD) — com a
base ancorada, o LO livre soa igual nas duas leituras; pulso largo
29% vs relatos de 35%; tapers dos knobs sem mapa confiável no OCR da
lista de peças; amplitudes iguais por forma de onda (noise dentro da
faixa do service manual); glide RC-log com tau até 10 s vs spec de
taxa por oitava (1 ms–1 s/oitava); referência absoluta do keyboard
control (nota 60 arbitrária); expoente exato do taper da mod wheel;
drift de aquecimento ausente; vazamento residual da mod wheel não
modelado (o service manual exige nenhuma modulação evidente com a
wheel embaixo).

## Demos

**Não regeneradas — e provado desnecessário**: renderizei as seis para
`/tmp` com o motor novo e as seis saíram **bit-idênticas** às de
`demos/` (defaults neutros: ganho 0,8 exato, A-440 desligado nas
demos). Nível e sonoridade inalterados.
