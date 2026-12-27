# Agente 6 (Tito, inspetor) — teste funcional da integração 3D do Mr. M

Data: 27/12/2026. Teste executado de verdade sobre a integração do Ciro
(`docs/3d-agente-4-ciro.md`), sem corrigir código e sem push.

## Veredito: **REPROVADO** (hit-testing)

Build, motor, presets, estado, rodas, teclado, MODE, barra, snapshot e
robustez passam. Reprova por **um defeito funcional de hit-testing**
introduzido pelos bounds de sprite (rocker 90×42 / knob D/0,62) somados
ao deslocamento das rodas: **o centro do rocker DECAY é clicável como
roda de modulação, não como DECAY**, nos três tamanhos. Bordas dos
knobs CUTOFF e FILTER ATTACK também caem em rockers vizinhos. Correção
volta para a equipe; critério de aceite no fim.

## 1. Build Release completo

- `cmake --build build -j4 --clean-first` (Release): interrompido a
  ~53% por restart da VM (não é falha do código); retomado incremental
  após reinstalar headers X11 do cache de pacotes
  (`libxrandr-dev`/`libxinerama-dev`/`libxcursor-dev`/`libxfixes-dev`,
  perdidos no restart) e concluído **EXIT=0** em 10m41s de relógio
  (VM compartilhada, load ~5).
- Alvos gerados: VST3 (`.so` + `moduleinfo.json` v0.7.2, CID
  `ABCDEF019182FAEB476162724D6E6D67`), Standalone, `snapshot`,
  `engine_test`, `editor_test`, `render_demo`.
- Warnings: **1**, pré-existente do JUCE/VST3 SDK
  (`juce_VST3ModuleInfo.h` memcpy `PClassInfo`), nenhum do código do
  projeto nesta compilação.
- Standalone sob Xvfb: abre e fica aberto (timeout 6 s, exit 124; só
  aviso ALSA sem placa na VM).

## 2. Testes existentes (totais exatos)

| Suíte | Resultado |
|---|---|
| `engine_test` | **152 ok / 0 falhas**, exit 0 |
| `editor_test` (xvfb) | **91 ok / 0 falhas**, exit 0, 7,96 s |

`editor_test` cobre: update checker (fixture), JSON, **30 presets de
fábrica** (48 params cada, render medido, RMS/picos impressos), troca
de preset com nota ativa, preset do usuário salvar/listar/carregar/
modificado (`Nome*`)/export-import/excluir, hit-test de centro de
`cutoff`, barra (nome+update), `noisePink`, `pitchWheel`, `modWheel`,
`filterModOn`, `glideOn` e teclado em 832/1280/2048 px, rodas
MIDI→tela, WHITE/PINK invertido (borda PINK 57,7 × WHITE 42,9),
tamanho lembrado e estado antigo.

**Buracos que o `editor_test` não cobre** (e onde o defeito morava):
hit-test dos outros 46 ids — em especial **`decayOn`** (testa
`glideOn`, não o vizinho), POWER/OSC.3 verticais, MODE, resto da barra
(prev/next/save/delete/export/import), corpo inteiro dos controles
(só centro), teclado nota a nota e bordas.

## 3. Probe próprio (verificação adicional)

Probe descartável em `build/tito/probe.cpp` (fora do código-fonte,
compilado reusando flags/link do `editor_test`; **nenhum teste
existente foi editado ou enfraquecido**): 36 checks — centro dos 53
ids de componente + MODE ×3, grade no corpo (knobs: centro + 8 pontos
a 0,27·lado; rockers: grade 5×3 no corpo 45×16/16×45; barra/rodas/
MODE: centro+bordas; **542 pontos/tamanho**), teclado 44 notas
(41–84, brancas e pretas, hit + geometria da nota) e bordas externas,
MODE clique↔param, rockers clique→param (power/noisePink/osc3Control/
decayOn/glideOn), barra next/prev, rodas via MIDI real pelo
`processBlock`, repaint, resize rápido, abrir/fechar, estado
save/recall. Resultado: **30 ok / 6 falhas**, todas de hit-test:

### FALHA 1 — DECAY: centro e ~35% do corpo clicam na roda MOD (severidade: alta)

Reprodução exata (qualquer tamanho 0,65×/1×/1,6×): clicar no centro
visual do rocker DECAY (painel lógico (140,550); canvas 1× ≈ (178,579))
acerta `modWheel`, não `decayOn`. Idem 6 dos 15 pontos da grade do
corpo (fileiras centro e inferior, colunas centrais).

Causa medida: bounds do `decayOn` = 90×42 centrados em (140,550) →
(95,529)–(185,571); bounds da roda mod = (129,549)–(157,667), criada
depois (z-order acima) e deslocada para cima na integração 3D
(backup procedural: rodas em y=577, rocker 51×22 — sem sobreposição).
A roda cobre x129–157 (62% da largura do corpo 45) × y549–558 (56% da
altura do corpo 16), incluindo o centro. Na prática o DECAY só alterna
clicando nas pontas esquerda/direita ou na fileira superior do corpo;
o clique natural no meio mexe na modulação. `glideOn` passa (centro
y=518, acima da roda), o que explica o `editor_test` verde.

### FALHA 2 — CUTOFF e FILTER ATTACK: borda esquerda do knob cai em rocker (severidade: média)

Reprodução: ponto esquerdo do disco do knob (painel lógico ≈ (858,114)
no CUTOFF; ≈ (858,202) no FILTER ATTACK) acerta `filterModOn` /
`keyControl2`, alternando o parâmetro vizinho em vez de arrastar o
knob. Grade: CUTOFF 1 ponto/tamanho (3 a 832 px por arredondamento),
FILTER ATTACK idem. Causa: bounds do rocker horizontal 90×42
(`filterModOn` (774,89)–(864,131); `keyControl2` (774,193)–(864,235),
criados depois dos knobs) invadem o disco visível (centro x=877,
raio 22 → borda x=855).

### Observação menor — área clicável muito maior que o corpo

Bounds de sprite fazem a área de clique do rocker ser 90×42 para corpo
45×16 (5,6× a área; backup: 51×22) e a do knob, o quadrado D/0,62
(cantos vazios clicáveis). Sobreposições em área vazia: glide×decay
90×10 px lógicos, rockers×teclado 11 px, vários knob×rocker de 1–22 px.
Clique em painel vazio perto de um controle pode alterná-lo. Não
reprova sozinho, mas a correção natural da Falha 1/2 (restringir o
hit-test ao corpo, ex. `hitTest()` no `PanelSwitch`/slider, ou bounds
menores com desenho fora dos bounds) resolve junto.

Todo o resto do probe passou nos três tamanhos: centro dos outros 52
ids, corpo de todos os demais knobs/rockers (incl. WHITE/PINK e POWER
verticais, OSC.3), MODE ×3, barra inteira (8 botões), rodas (5 pontos
cada), **teclado 44/44 notas** (brancas/pretas, primeira/última) e
bordas externas fora do teclado. Nota de método: a nota por posição
foi conferida pela geometria dos retângulos das teclas, porque
`getNoteAndVelocityAtPosition` usa `reallyContains`, que exige peer
(janela do host) e retorna −1 para tudo no harness sem peer — artefato
do teste, não do plugin; o hit (`getComponentAt`) é o teclado nas 44.

## 4. Comportamento

- Presets de fábrica: 30/30 carregam e renderizam (editor_test).
  Usuário: salvar/carregar/excluir/export/import OK (editor_test);
  barra next/prev troca de verdade (probe: `Init*` → `Funk Lantern
  Bass` → prev) e Excluir desabilitado para fábrica.
- Estado: save/recall completo no probe — **48/48 parâmetros
  idênticos**, `editorWidth=1024` e `presetName` sobrevivem, editor
  recarregado abre a 1024 px; estado corrompido ignorado sem crash;
  estado antigo sem propriedades abre no padrão (editor_test).
- MODE: clique POLY/UNISON → param 1/2 + toggle; param→MONO reflete
  nos botões. Rockers verticais alternam o parâmetro no clique.
- Rodas acompanham MIDI real: bend 16383 + CC1 127 pelo `processBlock`
  → sliders >0,99; centro/zero → ~0 (além do teste por atomics).
- Snapshot: regenerados os 3 tamanhos em `/tmp/tito-snap` —
  **byte-idênticos** aos do Ciro (md5 confere): 1280×860
  (1.064.402 B), 832×559 (516.732 B), 2048×1376 (2.489.106 B). Os dois
  closes são crops exatos do grande, conferidos pixel a pixel:
  `knobs-teclado` 992×1224 em (64,152), `plaqueta` 512×416 em
  (1440,608). Os 5 `painel-v0.7.2-3d*.png` estão íntegros.

## 5. Robustez / tamanhos

- Abrir/fechar editor (`createEditor`) + paint 20×: 690 ms total
  (34,5 ms/editor), RSS estável 100.012 KB antes/depois (sem vazamento
  grosseiro; assets decodificados uma vez, ~100 MB residentes).
- Resize rápido 200× alternando 832↔2048 (+10 paints): 767 ms, estado
  final consistente (`editorWidth=832`).
- Repaint inteiro (software, VM compartilhada — número grosseiro):
  50,7 ms @832×559, 36,2 ms @1280×860, 77,2 ms @2048×1376 por frame
  (média de 20). Uso normal repinta só retângulos (LED/rodas), então
  não é custo por interação; registrado como teto.
- Binários Release Linux: Standalone **19.401.600 B**, VST3 `.so`
  **20.033.880 B** (idem Ciro), `editor_test` 19.380.544 B,
  `snapshot` 19.349.208 B, `engine_test` 144.512 B.
- Assets embutidos: **15 arquivos, 6.767.132 B** (fundo.jpg 616.495 +
  3 filmstrips de knob 5.677.345 + roda/rockers/LEDs 473.292);
  `libMrMAssets.a` 6.794.662 B. `assets/fundo.png` (6.208.752 B) fora
  do binário, como documentado.

## 6. IDs de parâmetros / automação vs. backup

- Backup `.backup-v0.7.2-procedural/` contém só `PluginEditor.cpp/h`,
  `tests/editor_test.cpp` e `CMakeLists.txt` — **não contém o
  `PluginProcessor`**, logo o layout APVTS não é difável diretamente
  contra ele. Conferência indireta completa:
  - IDs referenciados no editor (knobs, switches, barra, rodas,
    `getParameter`/`getRawParameterValue`, expandindo os loops
    range/wave/level/on/detune): **54 no backup = 54 no atual,
    conjuntos idênticos** (53 ids de componente + `mode`, cujos botões
    não têm component ID).
  - Layout atual: **48 parâmetros** (`ParameterID{id, 1}`), todos os
    44 com controle no editor presentes + `drift`/`legato`/
    `unisonDetune`/`velocity` só-automação; os 30 presets de fábrica
    trazem 48 ids cada e todos resolvem no layout (editor_test);
    estado salvo mantém o ID `MiniMoogState`.
  - Diff do `editor_test` vs. backup: só a medição WHITE/PINK
    (topo/base → borda direita, documentada pelo Ciro); nenhum outro
    teste removido/enfraquecido.
  - Diff do `CMakeLists.txt`: só BinaryData dos assets + link
    `MrMAssets` nos três alvos.
- Conclusão: nenhuma evidência de mudança de id/automação; a ressalva
  é só a ausência do processor no backup.

## Critério de aceite da correção

1. Centro e corpo inteiro do DECAY acertam `decayOn` nos 3 tamanhos
   (probe 36/36), sem quebrar roda mod (5 pontos) nem GLIDE.
2. Disco inteiro de CUTOFF/FILTER ATTACK (e demais knobs) acerta o
   próprio knob; corpo dos rockers idem.
3. Adicionar ao `editor_test` (sem enfraquecer os atuais): centro de
   `decayOn` e borda esquerda de `cutoff`/`fAttack` nos 3 tamanhos —
   é o buraco que deixou o defeito passar.
4. `engine_test` 152/152 e `editor_test` verdes; snapshots regenerados
   se a geometria visual mudar.

---

# Ciclo 2 — reavaliação (27/12/2026)

Reexecução de verdade sobre as correções do Ciro
(`docs/3d-agente-4-ciro.md`, seção Ciclo 2), sem corrigir código e sem
push. Probe atualizado em `build/tito/probe.cpp` (cópia do ciclo 1 em
`build/tito/probe-ciclo1.cpp`); nenhum teste existente foi editado por
mim — o `editor_test` novo é o do Ciro.

## Veredito ciclo 2: **APROVADO**

Os quatro itens do critério de aceite do ciclo 1 estão atendidos e
medidos abaixo. Nenhuma falha funcional encontrada nesta reavaliação;
restam só as ressalvas menores no fim (nenhuma reprova).

## 1. Build Release

- `cmake --build build -j4` (Release, incremental sobre o build do
  Ciro — não foi `--clean-first`): **EXIT=0** em 36 s, recompilando
  `PluginEditor.cpp`/`editor_test.cpp` (mais novos que os binários) e
  relinkando todos os alvos: VST3, Standalone, `snapshot`,
  `engine_test`, `editor_test`, `render_demo`.
- VST3: `moduleinfo.json` v0.7.2, CID
  `ABCDEF019182FAEB476162724D6E6D67` (o mesmo do ciclo 1).
- Binários conferem byte a byte com a tabela do Ciro: Standalone
  **18.750.872 B**, VST3 `.so` **19.379.056 B**; `editor_test`
  18.733.912 B, `snapshot` 18.698.480 B, `engine_test` 144.512 B.
- Assets embutidos conferidos no disco: **15 arquivos, 6.111.689 B**
  (fundo.jpg 779.766 + 14 sprites 5.331.923), idem Ciro;
  `libMrMAssets.a` 6.139.222 B.
- Warnings na recompilação: os pré-existentes de `Engine.h`
  (sign-conversion), JUCE (`processBlock` escondido), `JsonMini.h`,
  `UpdateChecker.h`, mais 2 no `PluginEditor.cpp`
  (`placeSwitch` parâmetro `w` não usado, `arcPath` não usada) —
  nenhum erro, nenhum warning novo de comportamento.
- Standalone sob Xvfb: abre e fica aberto (timeout 6 s, exit 124; só
  aviso ALSA sem placa na VM).

## 2. Testes existentes (totais exatos)

| Suíte | Resultado |
|---|---|
| `engine_test` | **152 ok / 0 falhas**, exit 0 |
| `editor_test` (xvfb) | **106 ok / 0 falhas**, exit 0, 8,4 s |

Eram 91 no ciclo 1; os **+15** são exatamente o critério pedido:
centro de `decayOn`, borda esquerda de `cutoff`/`fAttack`, feltro
acima das brancas e topo de preta, ×3 tamanhos (832/1280/2048) —
todos `ok` no log. Presets: **30/30 de fábrica** carregam e
renderizam (RMS/picos impressos), usuário salvar/listar/carregar/
`Nome*`/export-import/excluir OK, WHITE/PINK invertido (borda PINK
98,9 × WHITE 73,2, como no relatório do Ciro).

## 3. Probe próprio ciclo 2 — 51 checks, 0 falhas

Mesma base do ciclo 1 (centro dos 53 ids, grade no corpo 542
pontos/tamanho, teclado 44 notas, MODE, rockers clique→param, barra,
rodas via MIDI real, repaint, resize, abrir/fechar, estado), mais os
checks novos do critério, nos 3 tamanhos:

- **DECAY centro/corpo**: grade densa 7×5 = **35 pontos/tamanho**
  (x ±21, y ±8 sobre o corpo visual 44×19, centro lógico (140,542)):
  **0 falhas** nos 3 tamanhos. A Falha 1 do ciclo 1 (centro caía em
  `modWheel`) está corrigida.
- **Disco inteiro CUTOFF/FILTER ATTACK**: anel de 16 direções a
  r=20,5 + borda esquerda a r=21,5 (corpo D=44, raio 22), e 8
  direções a 0,29·lado em **todos os 27 knobs**: **250
  pontos/tamanho, 0 falhas**. A Falha 2 do ciclo 1 está corrigida.
- **Feltro acima das brancas**: 26 pontos/tamanho (centro de cada
  branca fora de preta, y=12 na faixa de 26) **não** acertam o
  teclado; topo das **18 pretas** acerta o teclado. 0 falhas.
- **Teclado 44/44 notas** (41–84, brancas e pretas) + bordas externas
  fora, nos 3 tamanhos. Nota por geometria dos retângulos (preta com
  prioridade), mesma nota de método do ciclo 1 (`reallyContains`
  exige peer).
- **Centro dos 53 ids** e grade no corpo (542 pontos, incl. GLIDE,
  POWER/WHITE/PINK/OSC.3 verticais, barra inteira, MODE ×3, rodas 5
  pontos cada): 0 falhas nos 3 tamanhos.
- **Comportamento**: MODE clique POLY/UNISON→param 1/2 e param→MONO
  reflete; rockers power/noisePink/osc3Control/decayOn/glideOn
  alternam o parâmetro no clique; barra next/prev troca de verdade
  (`Init*` → `Bass · Funk Lantern Bass` → `FX · Robot Mod FX`, volta
  com wrap da lista de fábrica) e Excluir desabilitado para fábrica.
- **Rodas MIDI real** pelo `processBlock`: bend 16383 + CC1 127 →
  sliders >0,99; centro/zero → ~0.
- **Estado**: save/recall **48/48 parâmetros idênticos**,
  `editorWidth=1024` e `presetName` sobrevivem, editor recarregado
  abre a 1024 px, estado corrompido ignorado sem crash.
- **Robustez**: abrir/fechar+paint 20× em 676 ms (33,8 ms/editor),
  RSS 79.244→79.248 KB; resize rápido 200× em 774 ms terminando
  consistente; repaint inteiro 38,8 ms @832×559, 33,3 ms @1280×860,
  77,7 ms @2048×1376 por frame (VM compartilhada, número grosseiro).

**Ajuste de método divulgado** (não é enfraquecimento): na primeira
rodada do probe ciclo 2, o ponto superior da grade das rodas
(fy=0,06, y lógico 549) falhou 1×/tamanho em `modWheel` — porque
(140,549) está **dentro do corpo visual do DECAY** (y 532,5–551,5
sobre o topo da fenda MOD), onde o clique correto é `decayOn`. O
ponto da roda desceu para fy=0,12 (y=556, logo abaixo do corpo/hit
do DECAY, na face da roda) e entrou check explícito da
sobreposição: (140,549)→`decayOn`, (140,556)→`modWheel`, nos 3
tamanhos. É o comportamento que o Ciro documentou ("a roda continua
clicável abaixo dele"), medido dos dois lados da fronteira.

## 4. Snapshot

Regenerados os 3 tamanhos em `/tmp/tito2-snap` — **byte-idênticos**
aos do Ciro (md5 confere): 832×559 (535.523 B), 1280×860
(1.097.329 B), 2048×1376 (2.572.894 B). Os closes são crops exatos
do grande, conferidos pixel a pixel: `knobs-teclado` 992×1224 em
(64,152), `plaqueta` 512×416 em (1440,608). Os 5
`painel-v0.7.2-3d*.png` estão íntegros e correspondem ao código
atual.

## 5. Critério de aceite do ciclo 1 × evidência

1. Centro/corpo do DECAY → `decayOn` nos 3 tamanhos, sem quebrar
   roda MOD nem GLIDE: **sim** (35/35 por tamanho; roda 5/5 +
   fronteira 549/556; GLIDE na grade do corpo e no clique→param).
2. Disco inteiro de CUTOFF/FILTER ATTACK e demais knobs, corpo dos
   rockers: **sim** (250/250 por tamanho; grade do corpo 542/542).
3. `editor_test` ganhou centro de `decayOn` e borda esquerda de
   `cutoff`/`fAttack` nos 3 tamanhos, sem enfraquecer os atuais:
   **sim** (91→106, +15 incluindo feltro/topo de preta; suíte
   inteira verde).
4. `engine_test` 152/152 e `editor_test` verdes; snapshots
   regenerados: **sim** (152 e 106; snapshots byte-idênticos).

## Ressalvas menores (não reprovam)

- A sobreposição DECAY×fenda MOD é real por geometria: os ~5,5 px
  inferiores do corpo do DECAY cobrem o topo da fenda/face da roda
  MOD, e ali o clique alterna o DECAY em vez de mexer na roda. É
  coerente com o visual (a peça está por cima), mas quem mirar no
  topo extremo da roda MOD acerta o DECAY.
- Glissando para o feltro sustenta a última nota até soltar
  (documentado pelo Ciro; não dispara branca nova) — não medido no
  probe, que testa hit, não arrasto com peer.
- Repaint inteiro a 2048 px ficou em 77,7 ms/frame nesta VM
  compartilhada (teto grosseiro; uso normal repinta só retângulos).
- Warnings de código morto no `PluginEditor.cpp` (`w` não usado em
  `placeSwitch`, `arcPath` não usada) — limpeza opcional, sem efeito
  funcional.

---

# Ciclo 3 — reavaliação (27/12/2026)

Reexecução de verdade sobre a integração final do Ciro
(`docs/3d-agente-4-ciro.md`, seção Ciclo 3: fundo novo, sprites
refeitos, knobs A/B, DECAY fora da fenda, pretas 52%/61%), sem
corrigir código e sem push. Probe atualizado em `build/tito/probe.cpp`
(cópia do ciclo 2 em `build/tito/probe-ciclo2.cpp`); nenhum teste
existente foi editado por mim.

## Veredito ciclo 3: **APROVADO**

Nenhuma falha funcional encontrada. DECAY, bordas de CUTOFF/FILTER
ATTACK, feltro, teclado, presets, estado, rodas MIDI e snapshot
passam nos três tamanhos, com as evidências abaixo. Ressalvas
menores no fim (nenhuma reprova).

## 1. Build Release

- `cmake --build build -j4` (Release, incremental — binários já
  estavam mais novos que `Source/PluginEditor.cpp` e os assets):
  **EXIT=0**, todos os alvos verdes (VST3, Standalone, `snapshot`,
  `engine_test`, `editor_test`, `render_demo`), sem recompilação.
- Binários conferem byte a byte com a tabela do Ciro ciclo 3:
  Standalone **23.424.648 B**, VST3 `.so` **24.061.024 B**;
  `editor_test` 23.411.784 B, `snapshot` 23.376.352 B,
  `engine_test` 144.512 B. CID do VST3 inalterado
  (`ABCDEF019182FAEB476162724D6E6D67`).
- Standalone sob Xvfb: abre e fica aberto (timeout 6 s, exit 124; só
  aviso ALSA sem placa na VM).

## 2. Testes existentes (totais exatos)

| Suíte | Resultado |
|---|---|
| `engine_test` | **152 ok / 0 falhas**, exit 0 |
| `editor_test` (xvfb) | **106 ok / 0 falhas**, exit 0, 8,2 s |

Mesmos 106 do ciclo 2 (critério do Tito intacto: centro de
`decayOn`, borda esquerda de `cutoff`/`fAttack`, feltro e topo de
preta ×3 tamanhos). Presets: **30/30 de fábrica** carregam e
renderizam (RMS/picos impressos), troca com nota ativa, usuário
salvar/listar/carregar/`Nome*`/export-import/excluir OK.
WHITE/PINK na assinatura nova (superior/inferior): PINK sup 114,8 /
inf 149,2 × WHITE sup 153,9 / inf 82,4 — idem Ciro.

## 3. Probe próprio ciclo 3 — 51 checks, 0 falhas

Mesma base dos ciclos 1–2 (centro dos 53 ids, grade no corpo 542
pontos/tamanho, disco dos knobs, teclado 44 notas, MODE, rockers
clique→param, barra, rodas via MIDI real, repaint, resize,
abrir/fechar, estado), com dois ajustes de método divulgados para a
geometria nova (não é enfraquecimento):

- **Fronteira DECAY×fenda refeita**: no ciclo 2 o check era
  "(140,549)=DECAY sobre o topo da fenda"; no ciclo 3 o DECAY subiu
  (centro lógico 530) e saiu da fenda, então o check virou os dois
  lados da fronteira nova, derivados dos bounds: borda inferior do
  corpo (dy=+8) acerta `decayOn` e o ponto logo abaixo (dy=+20,
  y lógico ~550, face da roda) acerta `modWheel` — nos 3 tamanhos.
  Geometria medida no probe @1280: centro do DECAY em (177,5; 560,2)
  no editor (= lógico (140,530) + barra), bounds 90×42; centro da
  roda MOD em (177,5; 625,9), bounds 28×118. A ressalva do ciclo 2
  ("mirar no topo extremo da roda MOD acerta o DECAY") **não existe
  mais**: o corpo do DECAY termina acima do bezel da fenda.
- **Feltro em 3 fileiras** (y=6/12/18, `whiteTopInset` 24; era só
  y=12): 78 pontos de feltro + 54 de topo de preta por tamanho,
  0 falhas. Pretas novas (52% do passo, 61% do comprimento)
  conferidas pela geometria dos retângulos, como antes.

Resultados por item, nos 3 tamanhos (832/1280/2048):

- **DECAY centro/corpo**: grade densa 7×5 = **35 pontos/tamanho,
  0 falhas**; fronteira DECAY/MOD acima, 0 falhas; GLIDE na grade do
  corpo e no clique→param.
- **CUTOFF/FILTER ATTACK bordas**: anel de 16 direções a r=20,5 +
  borda esquerda a r=21,5, e 8 direções a 0,29·lado em **todos os
  27 knobs**: **250 pontos/tamanho, 0 falhas**.
- **Centro dos 53 ids** e grade no corpo (**542 pontos**, incl.
  POWER/WHITE/PINK/OSC.3 verticais, barra inteira, MODE ×3, rodas
  5 pontos cada): 0 falhas.
- **Teclado 44/44 notas** (41–84, brancas e pretas) + bordas
  externas fora: 0 falhas. Nota por geometria dos retângulos (preta
  com prioridade), mesma nota de método dos ciclos anteriores
  (`reallyContains` exige peer).
- **Feltro**: não toca branca (78/78); topo das 18 pretas é teclado
  (54/54 nas 3 fileiras).
- **Presets/barra**: next/prev troca de verdade (`Init*` →
  `Bass · Funk Lantern Bass` → `FX · Robot Mod FX`), Excluir
  desabilitado para fábrica; 30/30 de fábrica no `editor_test`.
- **Estado**: save/recall **48/48 parâmetros idênticos**,
  `editorWidth=1024` e `presetName` sobrevivem, editor recarregado
  abre a 1024 px, estado corrompido ignorado sem crash.
- **Rodas MIDI real** pelo `processBlock`: bend 16383 + CC1 127 →
  sliders >0,99; centro/zero → ~0. MODE clique POLY/UNISON→param
  1/2 e param→MONO reflete; rockers power/noisePink/osc3Control/
  decayOn/glideOn alternam o parâmetro no clique.
- **Robustez**: abrir/fechar+paint 20× em 708 ms (35,4 ms/editor),
  RSS estável 105.028 KB; resize rápido 200× em 740 ms terminando
  consistente; repaint inteiro 45,2 ms @832×559, 34,4 ms @1280×860,
  81,1 ms @2048×1376 por frame (VM compartilhada, número grosseiro;
  uso normal repinta só retângulos).

## 4. Snapshot

Regenerados os 3 tamanhos em `/tmp/tito3-snap` — **byte-idênticos**
aos do Ciro ciclo 3 (md5 confere): 832×559 (532.240 B), 1280×860
(1.085.498 B), 2048×1376 (2.544.492 B). Os closes `knobs-teclado`
(992×1224 em (64,152)) e `plaqueta` (512×416 em (1440,608)) são
crops exatos do grande, conferidos pixel a pixel; o close novo
`switches` (1600×1237, 1.613.784 B) está íntegro. Os 6
`painel-v0.7.2-3d*.png` correspondem ao código atual.

## Ressalvas menores (não reprovam)

- Repaint inteiro a 2048 px ficou em 81,1 ms/frame nesta VM
  compartilhada (teto grosseiro; os assets A/B aumentaram o binário
  para ~23,4 MB e o RSS do editor para ~105 MB, como documentado
  pelo Ciro — quantizar segue decisão do Gabriel).
- Glissando para o feltro sustenta a última nota até soltar
  (documentado pelo Ciro; não dispara branca nova) — não medido no
  probe, que testa hit, não arrasto com peer.
- ON de GLIDE/DECAY à esquerda dos rockers é o preço documentado de
  tirar o DECAY da fenda; funcionalmente o estado alterna e lê pela
  metade saliente (clique→param medido), o julgamento visual é da
  Severa/Gabriel.

---

# Ciclo 4 — reavaliação (27/12/2026)

Reexecução de verdade sobre o ajuste fino do Ciro
(`docs/3d-agente-4-ciro.md`, seção Ciclo 4: MODE com luz
`mode_botao`, rockers-palheta, rodas creme sem moldura, fundo
cinematográfico, plaqueta gravada, barra discreta, ponto de
referência da roda — bounds/frames/hit declarados inalterados),
sem corrigir código e sem push. Probe atualizado em
`build/tito/probe.cpp` (cópia do ciclo 3 em
`build/tito/probe-ciclo3.cpp`), recompilado e relinkado contra os
objetos/assets atuais; nenhum teste existente foi editado por mim.

## Veredito ciclo 4: **APROVADO**

Nenhuma falha funcional encontrada. O contrato de hit do ciclo 3
se mantém medido nos três tamanhos, o MODE novo acende/apaga com
o estado e acompanha o clique, e presets/estado/rodas MIDI/
teclado/snapshot passam, com as evidências abaixo. Ressalvas
menores no fim (nenhuma reprova).

## 1. Build Release

- `cmake --build build -j4` (Release, incremental — binários já
  mais novos que `Source/PluginEditor.cpp` 19h56 e os assets):
  **EXIT=0** em ~2 s, todos os alvos verdes (VST3, Standalone,
  `snapshot`, `engine_test`, `editor_test`, `render_demo`), sem
  recompilação — logo sem warnings novos a registrar.
- Binários conferem byte a byte com a tabela do Ciro ciclo 4:
  Standalone **23.449.400 B**, VST3 `.so` **24.081.680 B**;
  `editor_test` 23.432.440 B, `snapshot` 23.397.008 B,
  `engine_test` 144.512 B. `moduleinfo.json` v0.7.2, CID
  `ABCDEF019182FAEB476162724D6E6D67` inalterado.
- Assets embutidos conferidos no disco: **19 arquivos,
  10.816.888 B** (fundo.jpg 633.697 + 18 sprites PNG 10.183.191,
  incl. `mode_botao.png` 25.749) — idem Ciro; `assets/fundo.png`
  fora do binário.
- Standalone sob Xvfb: abre e fica aberto (timeout 6 s, exit 124;
  só aviso ALSA sem placa na VM).

## 2. Testes existentes (totais exatos)

| Suíte | Resultado |
|---|---|
| `engine_test` | **152 ok / 0 falhas**, exit 0 |
| `editor_test` (xvfb) | **106 ok / 0 falhas**, exit 0, 8,3 s |

Mesmos 106 dos ciclos 2–3 (critério do Tito intacto: centro de
`decayOn`, borda de `cutoff`, feltro e topo de preta ×3 tamanhos
832/1280/2048, todos `ok` no log). Presets: **30/30 de fábrica**
carregam e renderizam (RMS/picos impressos), troca com nota
ativa, usuário salvar/listar/carregar/`Nome*`/export-import/
excluir OK. WHITE/PINK na assinatura dos sprites novos: PINK
sup 143,7 / inf 153,1 × WHITE sup 161,6 / inf 125,2 (valores
mudaram com o sprite-palheta, inversão continua detectada).

## 3. Probe próprio ciclo 4 — 53 checks, 0 falhas

Mesma base dos ciclos 1–3 (centro dos 53 ids, grade no corpo 542
pontos/tamanho, disco dos knobs, DECAY denso, teclado 44 notas,
feltro/pretas, MODE, rockers clique→param, barra, rodas via MIDI
real, repaint, resize, abrir/fechar, estado), mais **2 checks
novos do MODE com luz** (51→53). Resultados, nos 3 tamanhos
(832/1280/2048) salvo indicação:

- **Hit-test geral**: centro dos 53 ids 0 falhas; grade no corpo
  **542 pontos/tamanho, 0 falhas** (incl. MODE ×3, barra inteira,
  rodas 5 pontos cada, POWER/WHITE/PINK/OSC.3 verticais); disco
  inteiro dos 27 knobs + anel CUTOFF/FILTER ATTACK **250
  pontos/tamanho, 0 falhas**. Bounds/frames inalterados se
  confirmam na prática.
- **DECAY**: grade densa 7×5 = **35 pontos/tamanho, 0 falhas**;
  fronteira DECAY fora da fenda / MOD logo abaixo 0 falhas nos 3
  tamanhos (geometria @1280 idêntica à do ciclo 3: centro do
  DECAY (177,5; 560,2), bounds 90×42; roda MOD (177,5; 625,9),
  28×118). Clique em `decayOn`/`glideOn` alterna o parâmetro.
- **MODE clique/estado/luz**: corpo dos 3 botões na grade dos 3
  tamanhos; clique POLY→param 1 + toggle, UNISON→param 2,
  param→MONO reflete nos botões. **Luz medida por pixel** (média
  de brilho/R dentro dos bounds, @1280): MONO aceso **199,8** ×
  POLY apagado 43,5 / UNISON apagado 46,8; após clique em UNISON,
  UNISON aceso **172,0** × MONO apagado 42,8 (MONO caiu de 199,8
  para 42,8) com param=2 — o aceso acompanha clique e estado,
  não é só pintura fixa. (Brilho = canal máximo; no laranja é o
  R, por isso B=R nos números.)
- **Teclado 44/44 notas** (41–84, brancas e pretas) + bordas
  externas fora, 0 falhas nos 3 tamanhos; feltro 78 pontos não
  toca branca, topo das pretas 54 pontos é teclado. Nota por
  geometria dos retângulos, mesma nota de método dos ciclos
  anteriores (`reallyContains` exige peer).
- **Presets/barra**: next/prev troca de verdade (`Init*` →
  `Bass · Funk Lantern Bass` → `FX · Robot Mod FX`), Excluir
  desabilitado para fábrica; 30/30 de fábrica no `editor_test`.
- **Estado**: save/recall **48/48 parâmetros idênticos**,
  `editorWidth=1024` e `presetName` sobrevivem, editor
  recarregado abre a 1024 px, estado corrompido ignorado sem
  crash.
- **Rodas MIDI real** pelo `processBlock`: bend 16383 + CC1 127 →
  sliders >0,99; centro/zero → ~0. Rockers power/noisePink/
  osc3Control/decayOn/glideOn alternam o parâmetro no clique.
- **Robustez**: abrir/fechar+paint 20× em 668,5 ms
  (33,4 ms/editor), RSS estável 104.720 KB; resize rápido 200×
  em 710,3 ms terminando consistente; repaint inteiro 18,6 ms
  @832×559, 33,1 ms @1280×860, 72,7 ms @2048×1376 por frame (VM
  compartilhada, número grosseiro; uso normal repinta só
  retângulos).

## 4. Snapshot

Regenerados os 3 tamanhos em `/tmp/tito4-snap` —
**byte-idênticos** aos do Ciro ciclo 4 (md5 confere): 832×559
(497.562 B), 1280×860 (1.015.634 B), 2048×1376 (2.374.665 B).
Gerado também `mode=2 + flip` @1280 (1.015.869 B, exit 0) — o
argumento novo do `tools/snapshot` funciona e produz imagem
distinta da padrão. Closes íntegros no disco: `knobs-teclado`
992×1224, `plaqueta` 512×416, `switches` 1568×1129 (777.063 B),
`knobs` 928×992 (771.189 B). Os `painel-v0.7.2-3d*.png`
correspondem ao código atual.

## Ressalvas menores (não reprovam)

- Repaint inteiro a 2048 px ficou em 72,7 ms/frame nesta VM
  compartilhada (teto grosseiro; binário ~23,4 MB e RSS do
  editor ~105 MB, como documentado — quantizar segue decisão do
  Gabriel).
- ON de GLIDE/DECAY à esquerda e versão mantida na plaqueta são
  decisões registradas (Ciro ciclo 4 / Gabriel); funcionalmente
  estado e clique medidos acima, julgamento visual é da
  Severa/Gabriel.
- Glissando para o feltro sustenta a última nota até soltar
  (documentado pelo Ciro) — não medido no probe, que testa hit,
  não arrasto com peer.

# Ciclo 5 — julgamento por tarefa (27/12/2026)

Regra nova do Gabriel: julgar cada frente ao terminar, correção em
paralelo; rodada completa no fim. Julgamento só das três frentes
abaixo, sem push e sem corrigir código. Integração no editor (Ciro)
não reprova a frente julgada, mas fica listada como condição da
rodada completa.

## 1. Reverb de mola, motor+processor — **APROVADO**

Evidências medidas por mim (não só o relato em `docs/ciclo5-reverb.md`):

- **`engine_test` rodado de verdade**: exit 0, **170 linhas `ok`,
  0 falhas**, "Todos os testes passaram" (~33 s nesta VM; binário
  20:31 UTC, posterior às fontes 20:30 UTC). Os **18 checks novos de
  reverb** estão todos verdes. `editor_test` também rodado: exit 0,
  todos passaram (o knob PHONES ainda inerte em Release não quebra).
- **Bypass idêntico**: o check não é tolerância — é
  `maxDiff(...) == 0.0` amostra a amostra (nota com feedback ligado,
  `volumePhones` legado em 1,0 × referência; e A-440 idem). No código,
  mix suavizado em 0 exato nem processa o tanque
  (`Source/Engine.h:957-968`).
- **Cauda/decay**: cauda audível pós note-off RMS 0,0480; em
  1,5–1,75 s RMS 0,0036; em ~3 s RMS 0,0001 (≤ −48 dB rel. nota,
  RT60 ≈ 2,5 s como relatado); mix 0 sem cauda (0,0000); mix
  monotônico e contido (razão máx./seco 1,2692); drip: 1ª chegada
  RMS 0,0314 só após a ida da mola, pico do molhado isolado 0,1350,
  queda de agudos 1,2946× (chirp); cauda 44,1 × 192 kHz razão 1,0014
  e troca de SR com cauda viva OK.
- **Estado antigo `volumePhones`** (probe próprio em /tmp, ligando os
  objetos atuais do processor; estado sintético sem nó `reverbMix` e
  com `volumePhones=1,0`): instância nova carrega `reverbMix=0,0000`;
  **instância com reverb aberto em 0,7 também volta a 0,0000** ao
  carregar o estado antigo (não herda); parâmetro `volumePhones`
  ausente do layout; ao ressalvar, o nó legado some e `reverbMix=0`
  persiste. Presets: tradução conferida em `Source/Presets.h`
  (fábrica → `reverbMix=0`, usuário antigo sem `reverbMix` → 0,
  rede de segurança em `applyPreset`).
- **Pior caso**: feedback external máx. + reverb máx. + volume máx.
  → pico **0,9898**, finito, RMS sustentado > 0,1 (teto preservado).
  Fechar o knob, POWER off e CC120 silenciam a cauda (RMS 0,0000
  nos três checks).
- **Demo** `demos/reverb-spring.wav` medida: 48 kHz estéreo, 8,80 s,
  pico 0,8910 (−1 dB, como relatado), finita; metade seca em
  silêncio já em 3,6 s; cauda molhada final decaindo monotonicamente
  (RMS 0,0266 → 0,0117 → 0,0050 → 0,0022 → 0,0010 em janelas de
  0,2 s de 7,8 a 8,8 s).

Pendência de integração (não é desta frente; para o Ciro, já
detalhada em `docs/ciclo5-reverb.md` "Para o Ciro"): religar o knob
`volumePhones`/`VOLUME` → `reverbMix`/`REVERB`
(`PluginEditor.cpp:774`), serigrafia PHONES/VOLUME → REVERB e
`variantB` (linha ~420). Até lá o knob está inerte e em Debug o
attachment para ID inexistente dispara `jassert` — conferir na
rodada completa.

## 2. Rodas em perspectiva (Otto) — **APROVADO** (a peça)

- **Sprite** `assets/roda.png` medido: 576×320 RGBA = 9 frames de
  64×320, contrato intacto. Face creme de largura constante (33 px
  de sprite de y=80 a y=240) com centro inclinando de x=37,0
  (y=80) a x=26,0 (y=240), slope ≈ **−0,069 px/px** (shear relatado
  −0,065; diferença é o limiar da minha medição), centro da face em
  x=32,0 no meio da célula (y=160) — centro preservado. Alpha
  (bbox x9–58, y44–294 por frame) **não clipa** nas bordas da
  célula; fase de estria avança frame a frame sem salto de bbox.
- **Cavidade no fundo atual** (pós-Luzia ciclo 5, `assets/fundo.png`
  reduzido à cena 1280×824, limiar escuro): fenda pitch com centro
  x=125,5/123,0/120,5 em y=555/590/625 (slope ≈ −0,071), largura
  ~20 px constante — a geometria que o shear mira continua lá
  depois do re-render da Luzia. No antes/depois
  (`docs/3d-rodas-ciclo5-antes-depois.png`) os vãos face↔fenda ficam
  paralelos ao longo do curso e as estrias continuam horizontais
  (shear, não rotação — correto para esta projeção).
- **Pendências do Ciro confirmadas ainda abertas** no código atual
  (integração final é a rodada completa, não reprova a peça):
  1. centro +1,3 px lógico em x — bounds ainda em
     `pitchWheel.setBounds(66, 542, 28, 118)` / `modWheel (126, …)`,
     centros (80,601)/(140,601) (`PluginEditor.cpp:1224-1225`);
  2. ponto de referência ainda em `dest.getCentreX()` fixo, sem
     acompanhar o shear (`dotX = centreX − 0,070 × (dotY − centreY)`);
  3. hit-test ainda retangular 22×110 (`PanelSlider::hitTest`),
     sem a faixa inclinada `|x − cx + 0,070 × (y − cy)| ≤ 11` —
     conferir o cruzamento com o DECAY acima da fenda MOD.

## 3. Iluminação (Luzia) — **APROVADO** no funcional/legibilidade

Escopo meu: só funcional/legibilidade; estética é Heitor/Severa.

- **Serigrafia não lavada**: medianas medidas por mim no
  `assets/fundo.png` final (cena 1280×824) batem com a tabela da
  Luzia — painel topo `#2A2118` L34,3, meio `#2E241B` L37,5,
  esquerda L41,6, direita L31,1, base L35,5; faixa L75,8; branca da
  frente `#EDDBCD` L221,8; fundo esq./dir. L51,1/35,3. O painel
  inteiro segue escuro (p50 L35,5, p95 L42,5; p99 L60 são
  divisórias/parafusos): serigrafia branca (~L240) mantém contraste
  de ~5× em luminância sobre qualquer zona do painel, inclusive a
  esquerda mais iluminada. O AO do topo escurece onde há texto, não
  o contrário.
- **Sem estouro**: nenhum clipping na cena (máx. L237,5, 0% ≥ 254);
  brancas sem estourar (p95 L225,1), pretas e fendas seguem
  legíveis como vazios escuros (medição da frente 2 acima).
- Entregas no lugar e coerentes: `assets/fundo.png` 2560×1648,
  `assets/fundo.jpg` 2560×1648, `docs/3d-fundo-preview.png`
  1280×824, antes/depois em `docs/3d-fundo-ciclo5-antes-depois.png`.
- Observação para os juízes de estética (não reprova no meu
  escopo): a faixa ficou ~9 L mais clara que o ciclo 4, como a
  própria Luzia registrou; se passar do ponto para o Gabriel, o
  botão é chave 52→48 W.

## Resumo do julgamento por tarefa

| Frente | Veredito | Correção pedida |
|---|---|---|
| Reverb de mola (motor+processor) | **APROVADO** | nenhuma; integração do knob/serigrafia é do Ciro |
| Rodas em perspectiva (Otto) | **APROVADO** (peça) | nenhuma no sprite; centro +1,3 px, ponto e hit-test inclinado são do Ciro |
| Iluminação (Luzia) | **APROVADO** (funcional/legibilidade) | nenhuma; estética com Heitor/Severa |

Nada reprovado nesta rodada por tarefa. Condições para a rodada
completa: Ciro integra (a) knob/serigrafia REVERB + `variantB` e
(b) centro/ponto/hit-test das rodas; aí eu retesto hit-test e
estado no editor integrado.

## Switches gangorra da Vera — preview ciclo 5 — **REPROVADO** p/ render final (funcional)

Julgado `docs/3d-switches-ciclo5-preview.png` (escala de design
90×42/42×90, pequeno 0,65×, zoom 3×, A/B × ciclo 4 × foto) contra
`docs/referencia-medida.md` §2 e `docs/checklist-visual.md`. Escopo:
leitura ON/OFF, envelope/hit, contrato de frames, verticais. Sem
correção minha, sem push.

### O que passa

- **Contrato de frames correto e consistente no preview**: frame 0 =
  primeira ponta levantada (esquerda/superior), frame 1 = segunda
  (direita/inferior); horizontais ON = frame 1, WHITE = frame 0
  (superior), PINK = frame 1 (inferior), GLIDE/DECAY ON = direita
  levantada (frame 1). Nada a mudar nos números de frame.
  Condicionante de integração (Ciro, não da Vera): OSC.3 CONTROL e
  POWER verticais exigem `invertRaised = true`, senão nascem com ON
  trocado nesses dois.
- **Opaco horizontal dentro do aprovado**: 95×43 px de sprite contra
  96×42 do ciclo 4 (±1), destino 90×42 e hit inalterados. Crista
  deslocada existe (pico medido f1 @0,61, f0 @0,35–0,38 — f1 um fio
  abaixo da faixa 0,62–0,68, ver correção 3). Sem metal/placa/pino,
  sem emenda desenhada: a peça é gangorra, não mais a palheta.

### Por que reprova (funcional, não estética)

1. **ON/OFF não é inequívoco isolado em 0,65×** (checklist: "sombra
   que denuncia ON/OFF num relance e no tamanho pequeno";
   referencia §2.3: um switch só, sem o par e sem zoom). Em escala de
   design, azul/laranja/branco leem pelo par lado a lado (posição da
   ondulação da crista); isolados e a 0,65× viram barrinha ondulada
   ambígua, e o **preto some nos dois frames** (f0 é o estado mais
   fraco dos oito, como a própria Vera registrou).
2. **Falta o sinal principal: vão + cunha de sombra sob a ponta
   levantada** (referencia §2.2.2/§9). No preview a parede inferior é
   uma **faixa granulada clara de espessura uniforme ao longo de toda
   a peça, nos dois frames** — não afina em cunha até ≤40% na ponta
   levantada, não há recorte triangular escuro (12–18% de H) nem
   cunha de sombra sobre o painel deslocada p/ baixo-direita sob a
   ponta levantada; sob a pressionada deveria restar só fio de
   contato. Sem isso o estado depende só da ondulação da crista.
3. **Verticais leem só pela posição da transição de tom**: azul
   WHITE/PINK e laranja distinguem no par, mas branco (GLIDE/DECAY
   na orientação vertical do preview) e preto são ambíguos isolados;
   não há vão/sombra denunciando qual ponta (superior × inferior)
   está levantada. Sombra fixa embaixo nos dois frames não denuncia.
4. **Envelope de alfa fora da tolerância**: alfa horizontal
   103–107×49 contra ~98–100×49 aprovado e ±2 px da referencia
   §2.1 (teto 102). Altura ok, hit ok (hit é o bound, não o alfa),
   mas a cauda fraca de sombra invade 1,5–3,5 px de design além do
   envelope — risco sobre serigrafia vizinha. **Vertical opaco
   40×100–105** também destoa da mesma peça girada (esperado
   ~43×95–100; W/L = 0,40 contra faixa 0,42–0,45 da referencia
   §2.1): mais estreito e mais comprido que o horizontal.

### Correções exatas p/ novo preview (só switches; knobs/MODE/rodas congelados)

1. **Parede em cunha + vão triangular**: parede do lado da câmera
   cheia (25–32% de H) no braço pressionado, afinando até ≤40%
   disso na ponta levantada; vão sob a ponta levantada como recorte
   triangular **escuro e liso** (interior em sombra profunda, nunca
   faixa granulada clara), espessura projetada máx. 12–18% de H
   junto à ponta (≈3–4 px de design, sobrevivendo a 0,65× como
   ≥2 px). Faces de extremidade pressionada:levantada ≥1,6:1.
2. **Cunha de sombra no painel** sob a ponta levantada, deslocada
   0,03–0,06 L p/ baixo-direita, opacidade 35–50%, penumbra contida;
   sob a pressionada só fio de contato ≤0,02 L. Nas verticais, a
   cunha acompanha a ponta levantada (superior no WHITE, inferior
   no PINK) sem girar a luz.
3. **ΔL e crista**: crista f1 dentro de 0,62–0,68 (hoje pico @0,61);
   |ΔL topo pressionado × descida levantada| ≥30 nos oito estados
   (hoje branco f0 Δ23 e preto f0 fraco), sem recolorir as cores
   aprovadas nem neon; no preto, leitura por crista+vão+cunha, não
   clareando a peça.
4. **Envelope**: alfa horizontal ≤102×49 (alvo 98–100×49), mesmo
   centro, apertando a janela elíptica sem matar a cunha da
   correção 2; opaco manter 95±1×43±1; vertical opaco ~43×95–100
   (W 0,42–0,45 L), destino/hit 42×90 inalterados.
5. **Re-preview enxuto** p/ re-julgamento: cada cor h e v **isolada**
   (sem o par ao lado) em escala de design e 0,65×, incluindo preto
   f0/f1, branco GLIDE/DECAY e azul WHITE/PINK nas posições reais;
   A/B × ciclo 4 pode ficar só no zoom. Grão da parede inferior
   some no render final com mais samples, mas o vão tem de nascer
   escuro já no preview.

Aprovado o novo preview nesses cinco pontos, render final liberado
sem nova rodada minha. Até lá, `assets/rocker_*.png` seguem os do
ciclo 4 (correto não sobrescrever).


---

## Ciclo 5 — Julgamento do preview do ícone do standalone (Luzia)

Objeto: `docs/icone-preview.png` + `tools/render_icon.py`. Baseline: hoje
não há ícone (`juce_add_plugin` em `CMakeLists.txt:35-57` sem
`ICON_BIG`/`ICON_SMALL`). Julgamento funcional (Tito): legibilidade
32/16 px, viabilidade de formatos, recomendação. Sem correção, sem push.

### Medição (a partir do script, não do olho)

Largura do logo / altura / traço (traço = 4,5/95 da largura do logo):

| conceito | logo (fração) | 32 px: L×A, traço | 16 px: L×A, traço |
|---|---|---|---|
| A Plaqueta | 0,69 | 22,1×7,0 px, 1,05 px | 11,0×3,5 px, 0,52 px |
| B Mini-instrumento | 0,73 | 23,4×7,4 px, 1,11 px | 11,7×3,7 px, 0,55 px |
| C Garra | 0,80 | 25,6×8,1 px, 1,21 px | 12,8×4,0 px, 0,61 px |

Consequências duras, iguais nos três:

- **16 px: nenhum lê "Mr. M".** Traço de 0,52–0,61 px é subpixel; o
  ampliado ×8 do preview confirma: mancha creme sobre escuro, sem
  forma de letra. Downscale do master **não** serve p/ 16 (nem 24).
- **32 px: leitura limítrofe.** Traço ~1,1 px lê no ampliado ×4 e
  "adivinha-se" no tamanho real — funciona p/ quem já conhece o nome,
  não p/ quem vê pela primeira vez na taskbar.
- **"YAGUARETÉ AUDIO" (A e C) é decorativo até ~128 px**: corpo de
  42–44/1024 → 1,4 px em 32, 2,8 px em 64. Idem parafusos do A
  (r=13/1024 → 0,4 px em 32): somem e viram sujeira.
- A gravação (fio quente + sombra, `draw_logo engraved=True`) em
  32/16 vira franja cinza que **reduz** o contraste do traço. Em
  rendição pequena tem de sair.
- Textura fotográfica (nogueira/painel/teclas recortadas de
  `assets/fundo.png`) em 32/16 vira ruído de luminância atrás do logo;
  só sobrevive como cor média. Fundo liso ganha em contraste.

### Veredito por conceito

**A — Plaqueta/nogueira: REPROVADO p/ ícone.** O mais bonito em
512, o pior em tamanho de launcher: menor logo dos três, moldura da
plaqueta + madeira + texto consomem ~55% da altura sem informar nada
em 32/16; silhueta final = quadrado marrom com barra preta. A
plaqueta já é a identidade **dentro** do plugin; no Dock/taskbar ela
não paga o espaço que ocupa.

**B — Mini-instrumento: APROVADO (2º lugar).** Logo mediano, mas é o
único cuja **categoria** sobrevive ao 16 px: a faixa de teclas vira
código de barras branco/preto inconfundível ("teclado/synth") mesmo
com as letras ilegíveis. Custo: madeira+teclas tomam 46% da altura e
empurram o logo p/ cima; em 64+ é o mais descritivo dos três.

**C — Garra Yaguareté: APROVADO COM RESSALVAS (recomendado).**
Maior logo (melhor leitura em 32 dos três), fundo escuro quase liso
(melhor contraste), e a garra laranja é o único elemento que continua
**distintivo** em 16 px (2–3 px laranja num mar de ícones escuros —
reconhecimento por cor, não por leitura) e amarra o ícone à marca
Yaguareté Audio recém-decidida. Ressalvas: (1) a faixa de nogueira
com "YAGUARETÉ AUDIO" (15% da altura) é peso morto abaixo de 128 px;
(2) garra fina demais em 32 — engrossar; (3) idem aos outros, 16 px
exige rendição própria (abaixo).

### Rendição simplificada p/ tamanhos pequenos (obrigatória)

Não é downscale: desenho dedicado, sem textura, sem gravação, sem
texto da marca.

- **16 e 24 px**: quadrado `#18130E` raio ~3 px (16) quase full-bleed;
  **um "M" só**, creme, traço ≥2 px em 16, altura ~10/16; garra
  laranja grossa (≥2 px) no canto superior direito ou ponto laranja
  como o "." do "Mr.". "Mr.M" inteiro em 16 com traço ≥1,5 px é
  geometricamente impossível (4 glifos em ≤14 px úteis) — não tentar.
- **32 e 48 px**: "Mr.M" sem "YAGUARETÉ AUDIO", logo ocupando
  ≥0,875 da largura (28/32 → traço ~1,33 px), fundo liso `#18130E`,
  garra engrossada, sem fio de gravação.
- **64 px p/ cima**: master C como está (com faixa e texto só ≥128;
  em 64 a faixa pode ficar, o texto some sozinho sem sujar muito).

### Viabilidade de formatos

- **.ico multi (Windows)**: viável já. Testei em memória com Pillow
  10.2 (o mesmo do script): ICO 16/24/32/48/64/128/256 sai com
  94–123 KB conforme o conceito. **Mas** entrada por tamanho com
  rendição própria exige montar o ICO com imagens distintas
  (`append_images`), não um `sizes=` de um master só — senão o 16 é o
  downscale reprovado acima.
- **.icns (macOS)**: viável via JUCE — `ICON_BIG`/`ICON_SMALL` no
  `juce_add_plugin` geram o `.icns` do bundle no build Mac (e o
  `.ico`/resource no Windows). Ressalva: o JUCE só recebe **duas**
  imagens; quanto de controle por tamanho ele preserva (o
  `ICON_SMALL` cobre 16/32?) tem de ser **verificado no artefato**
  (extrair o .ico/.icns do build e inspecionar as entradas), não
  assumido. Se o JUCE achatar p/ downscale, o caminho é .ico/.icns
  próprios fora do JUCE — mais CMake, só se a inspeção reprovar.
  Atenção também: cantos já arredondados (raio 0,185, alfa cobre
  97% do quadrado) + máscara do macOS = ícone menor no Dock; master
  p/ Mac idealmente full-bleed quadrado, o sistema arredonda.
- **PNGs Linux**: triviais de gerar (hicolor 16/24/32/48/64/128/256/
  512, com as rendições simplificadas em 16/24/32), mas o JUCE **não**
  instala `.desktop` nem ícones no Linux — quem entrega é o
  instalador/pacote. Sem esse passo, o standalone Linux continua sem
  ícone no menu mesmo com os PNGs no repo.
- **Pipeline**: gerar os PNGs finais **uma vez** e commitá-los
  (`assets/icon_1024.png`, `assets/icon_small.png`, PNGs hicolor);
  **não** rodar `render_icon.py` no CI — ele depende de
  `assets/fundo.png` e de fontes em caminho fixo Linux
  (`/usr/share/fonts/truetype/dejavu/...`), quebra em runner
  Windows/macOS. Script fica como ferramenta de dev, como está.
- Peso: irrelevante (PNG 256 ≈ 59–85 KB; ICO completo ≈ 0,1 MB).

### Recomendação

**C (Garra) como conceito**, com as três ressalvas acima e a rendição
simplificada 16/24/32 como parte do entregável — sem ela, qualquer
conceito reprova em 16 px. B é o plano B legítimo se o Gabriel
preferir reconhecimento de instrumento a marca. A, descartar p/
ícone (segue ótimo como plaqueta no painel). Próximo passo após
aprovação do conceito: Luzia gera master + rendições + PNGs
commitados; CMake ganha `ICON_BIG`/`ICON_SMALL`; aceitação =
inspecionar entradas do .ico/.icns gerados e screenshot do standalone
na taskbar/Dock/menu em 16/32 reais.

---

## Ciclo 5b — re-julgamento do re-preview switches gangorra (Vera)

Julgado `docs/3d-switches-ciclo5-preview2.png` + sprites
`/tmp/vera5b/` (192 samples) contra as minhas 5 correções do preview
ciclo 5, `docs/referencia-medida.md` §2 e `docs/checklist-visual.md`.
Sem correção minha, sem push. Medições abaixo são minhas (PIL, alfa
>200) salvo indicação.

### Veredito: **LIBERADO p/ render final**

As causas funcionais da reprovação anterior foram corrigidas e
medidas; o que resta é grão de parede que o render final a ~512
samples trata (eu mesmo registrei que grão some com samples, desde
que o vão nascesse escuro no preview — nasceu) e ressalvas
declaradas abaixo, nenhuma bloqueante.

### Correção a correção

1. **Vão/cunha/parede — atendido no funcional.** A ponta levantada
   agora é a ponta escura com sombra sob ela (fio escuro sob a ponta
   levantada no zoom 3×, nos dois frames e nas três cores), e a
   parede mantém a matiz (azul parede B−R=28, medido pela Vera;
   branco parede creme quente; preto parede abaixo do topo). A
   faixa inferior ainda lê granulada e de espessura quase uniforme
   no zoom 3× — é o grão de Cycles em área de sombra (desvio de L
   da parede azul caiu de 11,8 p/ 6,4 entre previews); condição do
   render final abaixo.
2. **Cunha de sombra só sob a levantada — atendido.** Alfa abaixo do
   corpo: mediana 89–99 sob a levantada × 0–4 sob a pressionada
   (Vera); no A/B e no zoom a sombra acompanha a ponta levantada
   também nas verticais (superior no f0/WHITE, inferior no f1/PINK),
   sem girar a luz.
3. **ΔL e crista — atendido, com recalibração registrada no preto.**
   Crista f1 @0,638–0,649 e f0 @0,340 (faixa 0,62–0,68/espelho).
   Terços externos medidos por mim (f0/f1): azul Δ32/37, branco
   Δ30/34, preto Δ22/26 no horizontal e Δ25/28 no vertical. O preto
   fica abaixo dos ≥30 que eu pedi, mas acima do piso ≥20 da
   referencia §8.2 e lê pela ponta preta + crista + cunha, sem
   clarear a cor aprovada — aceito; exigir ≥30 no preto seria
   recolorir, o que a referencia proíbe sem o Gabriel.
4. **Envelope/salto — atendido.** Opaco horizontal 94×43, centro
   (89,5; 44,0) idêntico f0/f1; alfa 98×46 (teto era ≤102×49).
   Vertical sem salto: centro x idêntico, y 89,5→90,5 (1 px de
   sprite = 0,5 px de design), comprimento 96→98, overlay f0+f1 sem
   deslocamento visível — a causa era `sensor_fit` AUTO, corrigida.
   Largura do corpo vertical 39–40 px (W/L ≈0,40, abaixo da faixa
   0,42–0,45): aceita como declarada — alargar estouraria a altura
   horizontal aprovada 43±1, destino/hit 42×90 inalterados.
5. **Leitura isolada design + 0,65× — atendido.** Cada cor isolada:
   a ponta escura (descida levantada) troca de lado entre f0/f1 e a
   posição da crista confirma; azul e branco leem em design e
   0,65×, preto vertical lê pela ponta preta superior×inferior,
   preto horizontal é o caso mais justo (0,65×: entalhe preto do
   lado levantado ainda discernível, sem folga). Contrato de frames
   inalterado e consistente (f0 = esquerda/superior levantada,
   f1 = direita/inferior; ON horizontal = f1, WHITE = f0, PINK =
   f1).

### Condições do render final (não são novo preview)

1. ~512 samples só nos rockers, como proposto; na folha final, a
   parede inferior não pode continuar lendo sola granulada uniforme
   no zoom — se continuar, volta só esse ponto.
2. Laranja não entrou no re-preview (escopo pedido): render final
   mede laranja h/v nos mesmos números (opaco/alfa/centro, ΔL
   terços, crista) e publica na folha A/B final; se falhar, re-render
   só do laranja.
3. Folha A/B do mesmo switch alternando estado + preview geral
   regenerados, como já planejado pela Vera.
4. Integração (Ciro, não reprova a peça): OSC.3 CONTROL e POWER
   verticais exigem `invertRaised = true`, senão nascem com ON
   trocado nesses dois.

---

# Ciclo 5 — rodada final integrada (27/12/2026)

Reexecução completa sobre a integração final do Ciro, sem corrigir
código e sem push. Probe atualizado em `build/tito/probe.cpp` (cópia
do ciclo 4 em `build/tito/probe-ciclo4.cpp`), recompilado/relinkado
contra os objetos atuais; nenhum teste existente foi editado por mim.

## Veredito final ciclo 5: **APROVADO** (com 1 ressalva conhecida)

Nenhuma falha funcional encontrada. A única ressalva é o mojibake
cosmético do vendor nas Classes do `moduleinfo.json` (bug do gerador
do JUCE 8.0.9, já documentado em `docs/ciclo5-yaguarete.md`, decisão
manter acento × tirar o acento só dos metadados é do Gabriel) — não
afeta CID, carregamento de projeto nem o nome no Factory Info/binário.

## 1. Build Release

- `cmake --build build -j4` (Release, incremental — binários mais
  novos que as fontes): **EXIT=0**, todos os alvos verdes (VST3,
  Standalone, `snapshot`, `engine_test`, `editor_test`,
  `render_demo`).
- Binários: Standalone **23.479.208 B**, VST3 `.so` **24.115.616 B**,
  `editor_test` 23.469.944 B, `snapshot` 23.426.816 B,
  `engine_test` 165.768 B — conferem com a tabela do Ciro ciclo 5.
- Standalone sob Xvfb: abre e fica aberto (timeout 6 s, exit 124;
  só aviso ALSA sem placa na VM).

## 2. Testes existentes (totais exatos)

| Suíte | Resultado |
|---|---|
| `engine_test` | **170 ok / 0 falhas**, exit 0 (~32 s) |
| `editor_test` (xvfb) | **118 ok / 0 falhas**, exit 0, 8,3 s |

118 = 106 do ciclo 4 + 12 novos do ciclo 5 (reverb
presente/legado fora/tooltip/attachment, centro +1,3 px e hit
inclinado das rodas, gangorra `invertRaised` + crista ON/OFF).
Gangorra medida no painel real (crista ON × OFF): `on1`
0,66 × 0,32 (ON direita levantada), `noisePink` 0,58 × 0,24
(PINK inferior / WHITE superior), `osc3Control` 0,61 × 0,24 e
`power` 0,61 × 0,24 (ON inferior, "ON" embaixo — `invertRaised`
funcionando nos dois). Presets 30/30 de fábrica, usuário
salvar/carregar/export-import/excluir OK.

## 3. Probe próprio ciclo 5 — 61 checks, 0 falhas

Base dos ciclos 1–4 (centro dos 53 ids, grade no corpo, disco dos
knobs, DECAY denso, teclado 44 notas, feltro/pretas, MODE+clique+luz,
rockers clique→param, barra, rodas via MIDI real, repaint, resize,
abrir/fechar, estado), atualizada: `volumePhones` → `reverbMix` na
lista de knobs, pontos das rodas na linha central inclinada e checks
novos abaixo. Nos 3 tamanhos (832/1280/2048) salvo indicação:

- **Hit-test geral**: centro dos 53 ids 0 falhas; grade no corpo
  **542 pontos/tamanho, 0 falhas** (incl. os 16 rockers gangorra
  h/v, MODE ×3, barra inteira, rodas); disco inteiro dos 27 knobs
  (incl. **REVERB**) + anel CUTOFF/FILTER ATTACK **250
  pontos/tamanho, 0 falhas**.
- **DECAY × rodas inclinadas**: grade densa 7×5 = **35
  pontos/tamanho, 0 falhas**; fronteira DECAY fora da fenda / MOD
  logo abaixo 0 falhas; faixa inclinada medida dos dois lados nas
  duas rodas ×3 tamanhos (centro inclinado no topo/baixo acerta,
  13 px fora da faixa nos cantos opostos não acerta) — 0 falhas.
  Geometria @1280: DECAY centro (177,5; 560,2), MOD centro
  (178,7; 625,9) = centro +1,3 px lógico do Otto, bounds 28×118.
- **Gangorra/`invertRaised`**: flag `true` só em `noisePink`,
  `osc3Control` e `power`, `false` nos outros 13 rockers (probe);
  leitura ON/OFF pela crista no `editor_test` (seção 2); clique em
  power/noisePink/osc3Control/decayOn/glideOn alterna o parâmetro.
- **Knob REVERB**: presente como `reverbMix`, `volumePhones` sem
  componente e sem parâmetro no layout; attachment reflete 0,7 e
  volta a 0 (probe + editor_test, tooltip do tanque de mola).
- **MODE**: corpo dos 3 botões na grade ×3 tamanhos; clique
  POLY→param 1, UNISON→param 2, param→MONO reflete; luz medida por
  pixel @1280: MONO aceso 199,9 × POLY 43,7 / UNISON 47,0; após
  clique UNISON aceso 172,2 × MONO apagado 42,9.
- **Teclado 44/44 notas** + bordas fora, feltro 78 pontos não toca
  branca, topo das pretas 54 pontos é teclado — ×3 tamanhos.
- **Rodas MIDI real** pelo `processBlock`: bend 16383 + CC1 127 →
  sliders >0,99; centro/zero → ~0.
- **Robustez**: abrir/fechar+paint 20× em 599 ms (30,0 ms/editor),
  RSS estável 104.984 KB; resize rápido 200× em 596 ms terminando
  consistente; repaint inteiro 16,1 ms @832×559, 27,7 ms @1280×860,
  60,9 ms @2048×1376 por frame (VM compartilhada, teto grosseiro;
  uso normal repinta só retângulos).

## 4. Estado antigo `volumePhones` → reverb 0

Probe com estado sintético sem nó `reverbMix` e com
`volumePhones=1,0`, carregado numa instância com reverb aberto em
0,7: **`reverbMix` volta a 0,0000** (não herda, não vira reverb);
ao ressalvar, o nó legado some e `reverbMix` persiste. Estado
normal save/recall: **48/48 parâmetros idênticos**, `editorWidth`
e `presetName` sobrevivem, estado corrompido ignorado sem crash.

## 5. Metadados Yaguareté Audio / CID

`moduleinfo.json` do build atual: Factory Info
`"Vendor": "Yaguareté Audio"` em UTF-8 correto (bytes
`Yaguaret\xc3\xa9 Audio`, conferido em Python), versão 0.7.2,
**CID inalterado** `ABCDEF019182FAEB476162724D6E6D67`
(controller `ABCDEF011234ABCD476162724D6E6D67`); CMake mantém
`PLUGIN_MANUFACTURER_CODE Gabr` / `PLUGIN_CODE Mnmg` e
`BUNDLE_ID com.Gabriel.MrM`. Ressalva conhecida: nas duas entradas
de Classes o vendor sai `Yaguaretￃﾩ Audio` (bytes
`ef bf 83 ef be a9`) — dupla codificação do gerador do JUCE com
fabricante não-ASCII; binário e Factory Info corretos, impacto só
cosmético em DAW que lê o moduleinfo no scan. Decisão do Gabriel
(manter × `Yaguarete Audio` sem acento só nos metadados), registrada
em `docs/ciclo5-yaguarete.md`; não reprova a rodada funcional.

## 6. Ícone ligado no CMake/instaladores

- CMake: `ICON_BIG assets/icon/icon-512.png` (512×512 RGBA) e
  `ICON_SMALL assets/icon/icon-32.png` (32×32 RGBA) no
  `juce_add_plugin` — JUCE gera `.ico`/`.icns` nos builds
  Windows/macOS.
- Windows (`installer/windows/MrM.iss`): `SetupIconFile` e atalhos
  usam `assets/icon/mr-m.ico` — conferido: **7 entradas**
  16/24/32/48/64/128/256.
- macOS (`installer/macos/build-pkg.sh`): confere `.icns` no bundle
  e avisa se faltar; `assets/icon/mr-m.icns` íntegro (11 entradas
  icp4–ic14) e master full-bleed `icon-macos-1024.png` no repo.
- Linux: hicolor 16/24/32/48/64/128/256/512 em
  `assets/icon/hicolor/*/apps/mr-m.png`, instalados por
  `build-packages.sh` (pacote + `.desktop` `Icon=mr-m`) e
  `install.sh` (usuário). Sintaxe dos três scripts shell: `bash -n`
  OK. Aceitação visual 16/32 em taskbar/Dock/menu segue pendente de
  build Windows/macOS (aqui só Linux) — lacuna já declarada.

## 7. Screenshots

Regenerados os 3 tamanhos em `/tmp/tito5-snap` —
**byte-idênticos** (md5 confere) a `painel-v0.7.2-3d-pequeno.png`
832×559 (502.963 B), `painel-v0.7.2-3d.png` 1280×860 (1.021.585 B)
e `painel-v0.7.2-3d-grande.png` 2048×1376 (2.366.203 B). Os 9
`painel-v0.7.2-3d*.png` estão íntegros; conferidos visualmente o
painel padrão (REVERB rotulado em OUTPUT, MODE MONO aceso, POWER
com ON embaixo, rodas na cavidade) e a folha `switches`
(padrão × flip, incl. OSC.3/POWER verticais e GLIDE/DECAY+rodas).

## Ressalvas menores (não reprovam)

- Mojibake do vendor nas Classes do moduleinfo (seção 5) —
  decisão do Gabriel pendente, cosmético.
- Ícone: aceitação em taskbar/Dock/menu 16/32 após build
  Windows/macOS pendente (só Linux nesta VM).
- Repaint inteiro a 2048 px 60,9 ms/frame nesta VM compartilhada
  (teto grosseiro; binário ~23,5 MB, RSS do editor ~105 MB).
- ON de GLIDE/DECAY à esquerda dos rockers: preço já registrado;
  estado lê pela ponta direita levantada e o clique está medido.

---

# Ciclo 5 — julgamento rápido preview3 switches (Vera, 27/12/2026)

Preview `docs/3d-switches-ciclo5-preview3.png` (128 samples, recorte
do painel montado). Sem correção minha, sem push.

## Veredito: **NÃO liberar o render final ainda — 1 correção pontual (vertical/POWER)**

Horizontais aprovados como estão; o bloqueio é só a cunha do
vertical preto. Corrigido esse ponto, libera sem novo julgamento
completo (re-preview só do preto v).

1. **Leitura ON/OFF isolada design + 0,65× — horizontais atendido.**
   Azul e laranja: f0 (esq. levantada) × f1 (dir. levantada/ON)
   trocam a cunha escura de lado sob o corpo e a crista confirma;
   lê isolado em design e em 0,65× (azul é o caso mais justo dos
   dois, mas a troca de lado da sombra é discernível no 0,65×).
   Números da Vera conferem com o que se vê: flip isolado 18,7%/
   19,3% (azul) e 21,2%/21,9% (laranja) da célula, cunha ΔL ~20
   contra o painel — o P0 da Severa (cunha zero no montado) está
   resolvido nos horizontais. Azul mais claro (134/160/162) lê na
   família da foto/ciclo 4 sem perder o ΔL de face (~30).
2. **Serigrafia ON sob a sombra — atendido nos horizontais.** No f1
   a cunha passa sobre o "ON" e o escurece, mas ele continua
   legível em design e no zoom 3× (azul e laranja); em 0,65× o ON
   é pequeno por escala, não pela sombra, e o estado lê pela
   cunha/crista. Não clarear mais a sombra por causa disso.
3. **Envelope/hit — aceito como declarado.** Corpo inalterado,
   alfa h 102–104×55 e opaco 96×43 (os +2 px são a ponta da
   sombra) dentro da célula destino 90×42, bounds/hit intactos.
   No re-preview do vertical, confirmar que o centro do *corpo*
   não anda entre frames (o centro do opaco anda 1 px de design
   por causa da sombra — isso não pode virar salto do corpo).
4. **BLOQUEIO — cunha do POWER vertical lê como segundo corpo.**
   No recorte montado (design, 0,65× e zoom), a cunha projetada
   para a direita é uma placa preta sólida, de largura parecida
   com a do switch, deslocada para baixo-direita e invadindo a
   cheek de madeira: lê como um segundo switch preto duplicado/
   solto ao lado do corpo, não como sombra sobre o painel — e a
   borda dela encobre parte do "ON". A leitura f0×f1 até existe
   (a placa desce no f1), mas pelo motivo errado. A ressalva da
   Vera ("encosta na cheek… sem virar moldura — conferir") se
   confirma como problema no montado.

## Correção pedida (só vertical, sem tocar nos horizontais)

- Cunha vertical: reduzir extensão lateral e núcleo opaco e
  suavizar a borda (feather), de modo que leia sombra projetada
  sobre o painel — sem placa sólida, sem invadir a cheek como
  corpo e sem encobrir o "ON"; manter ΔL suficiente p/ a troca
  de ponta ler em design + 0,65× (o flip atual de 14,6%/13,7%
  tem folga p/ ceder um pouco).
- Re-preview só do preto v (f0/f1 design + 0,65× + zoom, sobre o
  recorte montado) e, no render final, folha conferindo os
  verticais azul/laranja/branco com os mesmos parâmetros, como a
  Vera já previa.
- Liberado esse ponto: render final 512 samples das 4 cores h/v
  como proposto, sem mexer em azul/laranja horizontais aprovados.

---

# Ciclo 5 — julgamento rápido preview4 switches verticais (Vera, 27/12/2026)

Preview `docs/3d-switches-ciclo5-preview4.png` (128 samples, recorte
montado na geometria do editor, POWER centro lógico (1229,258),
destino 42×90) contra o meu bloqueio do preview3. Sem correção
minha, sem push. Horizontais aprovados intocados, como pedido.

## Veredito: **LIBERADO p/ render final**

O bloqueio do preview3 está resolvido e a leitura se manteve.
Render final 512 samples das 4 cores h/v liberado, sem novo
julgamento meu; na folha final, conferir os verticais azul/laranja
com os mesmos parâmetros (branco já veio neste preview).

1. **POWER sem placa duplicada — atendido.** No antes/depois em
   design, 0,65× e zoom 3× f1, a placa preta sólida à direita que
   invadia a cheek de madeira sumiu: resta gradiente de sombra
   suave à direita/baixo do corpo, lendo como sombra projetada
   sobre o painel, não como segundo switch. Números da Vera
   conferem com o visual: extensão 0,30→0,18, núcleo fora do corpo
   0,99→0,68, alfa da cunha à direita [254,242,242,236,187,86] →
   [252,185,147,77,5,0] (gradiente, sem platô opaco); envelope
   alfa>10 x22–72 → x22–68, alfa>200 x23–68 → x23–63, corpo x23–61
   intacto e centro sem andar entre frames; sem projeção além da
   ponta (alfa>10 y41–141 → y41–140).
2. **ON legível — atendido.** "ON" inteiro e limpo nos dois frames,
   em design, 0,65× e zoom 3× (preto e branco v); a sombra não
   encobre mais a borda da serigrafia. Fundo limpo + ON redesenhado
   com sprite por cima funcionou no montado.
3. **Leitura ON/OFF mantida — atendido.** Preto v f0 (sup.
   levantada) × f1 (inf. levantada/ON) troca a metade clara/escura
   do corpo em design e 0,65×; flip 13,2%/12,8% → 11,7%/11,5%
   (cede 1,5 pp, dentro da folga que registrei no preview3) e
   ΔL das metades f0 35/44, f1 45/20 — a inversão de tom continua
   inequívoca no par e discernível isolada, sem depender da placa.
   Branco v (GLIDE/DECAY, mesmos parâmetros): flip 11,0%/10,0%,
   transição de tom troca de metade f0×f1 e lê em design, 0,65× e
   zoom 3× f1, também sem placa nem ON encoberto — valida os
   parâmetros verticais fora do preto.

Ressalva única, não bloqueante: o preto v isolado em 0,65× segue o
estado mais justo dos verticais (leitura pela crista/ΔL, não pela
cunha) — já era assim e o flip medido confirma que não piorou além
da folga. Não clarear a peça por isso.

---

# Ciclo 5 — confirmação final (Tito, 27/12/2026)

Conferência rápida do fechamento (rockers finais 512 samples da
Vera + rebuild/screenshots do Ciro). Sem correção minha, sem push.

## Veredito final: **APROVADO — ciclo 5 fechado, com 1 ressalva visual P2**

1. **Testes 170/118 — confirmados rodando, não só relatados.**
   `./build/engine_test`: exit 0, **170 linhas `ok`, 0 falhas**
   ("Todos os testes passaram"). `xvfb-run -a ./build/editor_test`:
   exit 0, **118 linhas `ok`, 0 falhas**, incluindo hit-test
   glideOn/decayOn ×3 tamanhos (832/1280/2048) e gangorra
   on1/noisePink/osc3Control/power (crista ON 0,63/0,55/0,61/0,61).
   Bate com o relatado pelo Ciro no fechamento.
2. **Screenshots íntegros.** Os 9 `painel-v0.7.2-3d*.png` +
   `docs/3d-ciclo5-ab.png` + `docs/3d-switches-ciclo5-final.png`
   decodificam (PIL `load()`) e dimensões/bytes conferem com a
   tabela do fechamento do Ciro: padrão 1280×860/1.023.245 B,
   pequeno 832×559/503.503 B, grande 2048×1376/2.369.306 B,
   switches 1568×2022/1.248.703 B, output 864×976/500.274 B,
   rodas 735×795/348.849 B, A/B 1976×1371/2.135.264 B.
   Conferidos visualmente o padrão, o close OUTPUT e o close rodas.
3. **"ON" parcialmente coberto — sim, é só visual (serigrafia).**
   No close OUTPUT, o topo do "ON" do MAIN OUTPUT fica sob a
   sombra/ponta inferior do rocker azul (metade inferior legível;
   A-440 e POWER com "ON" inteiro); no close rodas, a ponta do
   "N" do ON do GLIDE encosta no rocker do DECAY (legível).
   Causa: o "ON" é texto desenhado no `paintPanel` do editor
   (MAIN OUTPUT em x1164–1194/y125–135) e o componente filho pinta
   o sprite por cima — o envelope de sombra do sprite final cobre
   o topo do glifo. Não é funcional: o rótulo não é componente,
   bounds seguem 90×42 (`placeSwitch`, mainOn cx1168/cy114) e o
   hit é só o corpo 48×24 (`PanelSwitch::hitTest`), inalterados;
   estado/clique provados pelos 118 checks acima e a leitura
   ON/OFF não depende do rótulo (crista + cunha, flip medido pela
   Vera/Severa). É regressão cosmética vs. ciclo 4 (lá os dois
   "ON" estavam inteiros), não bloqueio: fica como dívida P2 —
   se o Gabriel quiser, o ajuste é descer o "ON" do MAIN OUTPUT
   2–3 px lógicos (ou aparar o envelope), decisão dele, sem
   reabrir o ciclo.

Demais ressalvas já registradas seguem valendo e não bloqueiam
(mojibake do vendor nas Classes do `moduleinfo.json`, grão
residual de parede a 512 samples, ícone 16/32 pendente de build
Windows/macOS). Nada corrigido, nada enviado.
