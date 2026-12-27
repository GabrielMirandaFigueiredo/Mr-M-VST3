# Ciclo 5 — REVERB de mola (spring) no lugar do VOLUME/PHONES

Decisão do Gabriel (27/12/2026): o knob VOLUME do PHONES, decorativo,
vira **REVERB** — tanque de molas tipo amplificador Fender (drip/chirp
metálico, decay médio), padrão 0 = som idêntico ao anterior, amostra a
amostra. Frente: motor + processor (+ presets). Editor/serigrafia:
Ciro, depois (ver "Para o Ciro" no fim). Sem push.

## Parâmetro

| Item | Valor |
|---|---|
| ID (APVTS/host) | `reverbMix` |
| Nome exibido (host) | `Reverb` |
| Serigrafia do knob | `REVERB` |
| Faixa | 0,0–1,0 (linear no parâmetro) |
| Padrão | **0,0** (bypass exato) |
| Version hint | 2 (parâmetro novo; não desloca IDs de índice no AU) |
| Posição no layout | onde estava `volumePhones` (depois de `volume`) |
| Curva | no motor: ganho de retorno = `0,62 · mix^1,5`, suavizado τ≈20 ms |

## Destino do `volumePhones` (legado)

**Saiu do layout e da automação.** ID novo de propósito, para nada do
legado cair no reverb:

- **Estado antigo (DAW)** com `volumePhones` alto: o nó é desconhecido,
  removido em `setStateInformation`; `reverbMix` ausente carrega no
  default **0** → bypass exato, sem reverb audível.
- **Automação antiga** de `volumePhones`: não mapeia para `reverbMix`
  (IDs VST3 derivam do ID textual; a lane antiga fica órfã no host).
- **Presets de fábrica**: o banco gerado ainda traz `volumePhones`;
  `factoryPresets()` traduz para `reverbMix = 0` (som idêntico ao de
  antes, e aplicar um preset de fábrica zera um reverb aberto).
- **Presets do usuário antigos** (JSON sem `reverbMix`): forçados a
  `reverbMix = 0` ao ler/aplicar (`Presets.h`), nunca herdam o reverb
  aberto nem convertem phones em reverb.
- **Presets novos**: `captureCurrent` inclui `reverbMix`
  automaticamente; `volumePhones` não é mais capturado.
- `Params::volumePhones` restou só como campo legado ignorado
  (compatibilidade de API/testes); o processor o zera e o motor nunca
  o usa — nem como ganho, nem como mix.

## Desenho do tanque (`SpringReverb`, em `Source/Engine.h`)

3 molas em paralelo, cada uma um laço de atraso com realimentação:

| Mola | Ida | RT60 alvo | Peso | Damping (LP no laço) |
|---|---|---|---|---|
| 1 | 31,7 ms | 2,45 s | 1,00 | 3,9 kHz |
| 2 | 39,3 ms | 2,15 s | 0,85 | 3,5 kHz |
| 3 | 47,9 ms | 1,85 s | 0,70 | 3,1 kHz |

- **Dispersão (drip)**: cadeia de 5 allpasses de Schroeder em série
  **dentro** de cada laço (atrasos 0,07–0,71 ms, g≈0,50–0,66,
  diferentes por mola/estágio). Com g > 0 o atraso de grupo é maior
  nos graves: num transiente os agudos chegam primeiro e os graves
  depois — chirp descendente metálico. Cada reflexão atravessa a
  cadeia de novo e espalha mais, como na mola real. A saída é
  pós-dispersão: já a primeira chegada (após a ida de ~32 ms) tem o
  chirp.
- **Amortecimento**: passa-baixas de 1 polo no laço (tabela acima) —
  cada reflexão volta mais escura; brilho no ataque, cauda escura.
- **Entrada condicionada** como o tanque: passa-altas ~160 Hz +
  passa-baixas ~5,2 kHz (1 polo cada). Sem sub, sem brilho de estúdio.
- **Ganho do laço** calculado do tempo de ida e volta real
  (ida + atraso da cadeia) para o RT60 alvo: consistente entre
  sample rates (atrasos/coeficientes recalculados no `prepare`).
- **Estabilidade**: |fb| < 1, allpass tem magnitude 1 e o LP só
  atenua → laço contrativo em qualquer frequência. Sem alocação no
  `process` (buffers nascem no `prepare`), estados < 1e-15 zerados
  (sem denormal), não-finito limpa a mola.
- **Mistura em paralelo** na saída principal: entra o seco
  pós-VOLUME/pós-DC-blocker, o retorno soma **sem abaixar o seco**
  (como o pot de retorno do Fender). A tomada de feedback
  external-input é do seco, **antes** do reverb — o laço de feedback
  não inclui a mola. POWER/MAIN OUTPUT desligados fecham também o
  retorno (gate τ≈5 ms): silêncio total, inclusive a cauda. O A-440
  excita o tanque se o knob estiver aberto (está no caminho seco).
- **Bypass real em 0**: mix suavizado em 0 exato ⇒ o tanque nem é
  processado e a saída é a mesma amostra a amostra de antes do
  ciclo 5. Fechar o knob até 0 some com o retorno (suavização) e
  limpa o tanque; reabrir começa de tanque vazio. CC120
  (`allSoundOff`) também limpa o tanque. `getTailLengthSeconds`
  já era 10 s, cobre a cauda.
- **Teto preservado**: o retorno soma antes do teto final suave
  existente (identidade até 0,9, assíntota 0,99).

## Medições (48 kHz, motor direto)

Nota La3 (57) de 0,5 s, release curto, `reverbMix = 1`:

| Janela pós note-off | RMS | rel. RMS da nota |
|---|---|---|
| 0–0,25 s | 0,0664 | −6,1 dB |
| 0,5–0,75 s | 0,0143 | −19,5 dB |
| 1,0–1,25 s | 0,0036 | −31,4 dB |
| 1,5–1,75 s | 0,0009 | −43,6 dB |
| 2,0–2,25 s | 0,0002 | −55,5 dB |
| 2,5–2,75 s | 0,00006 | −67,5 dB |

Inclinação ≈ −24 dB/s ⇒ **RT60 ≈ 2,5 s** (decay médio, na faixa
pedida de 1,5–3 s); −60 dB rel. nota a ~2,4 s do note-off.

Sustentado (patch de fábrica, nota 57, RMS 1–3 s): seco 0,1596;
mix 0,3 → 0,1636; mix 0,5 → 0,1699; mix 1,0 → 0,2033 (+2,1 dB total,
pico 0,59). No máximo o molhado acompanha sem lavar o seco; em
0,3–0,5 é ambiência discreta.

**Drip** (burst quadrado agudo, nota 81, molhado isolado = mix1−mix0):
silêncio até a primeira ida (~32 ms); pico do molhado isolado 0,135
(seco 0,363); RMS por janela de 30 ms com os ressaltos das reflexões
(0,031 @30 ms, 0,061 @90 ms, 0,056 @150 ms, 0,052 @240 ms) e razão de
agudos (energia da diferença/energia) caindo de 0,169 (30–90 ms) para
0,131 (180–300 ms), razão 1,29× — chirp descendente presente.

**Sample rates**: cauda normalizada (RMS 1,5–1,75 s / RMS da nota)
praticamente igual em 44,1/48/96/192 kHz (−31,5/−31,4/−31,6/−31,5 dB);
razão 192k/44,1k = 1,001 no teste.

**Pior caso**: feedback external no máximo + reverb no máximo +
volume no máximo → pico 0,9898, finito (teto existente intacto).

## Demo

`demos/reverb-spring.wav` (8,8 s, 48 kHz estéreo): mesma frase
staccato em Mi menor (64-67-71-76-71-67-64 + nota final longa),
primeiro seca (`reverbMix = 0`), pausa de 0,4 s, depois com
`reverbMix = 0,7`. Normalização conjunta para −1 dB (mesmo fator nas
duas metades). Cauda da nota final: RMS 0,00065 seca vs 0,00722
molhada (antes da normalização).

## Testes

`tests/engine_test.cpp`, bloco "Ciclo 5" (18 checks novos; suíte
completa **170/170 verde**, ~2 min): default 0; bypass idêntico
amostra a amostra inclusive com feedback e com `volumePhones`
legado em 1,0 (nota e A-440); cauda audível/decay/RT; mix monotônico
e contido; drip (primeira chegada, pico, queda de agudos); cauda
consistente 44,1 vs 192 kHz e troca de SR no mesmo motor;
feedback+reverb no máximo sob o teto; fechar knob/POWER/CC120 matam
a cauda. `editor_test` também verde (presets de fábrica renderizam;
IDs dos presets válidos no APVTS).

## Para o Ciro (editor/serigrafia)

O knob do PHONES está **inerte** até religar (attachment para ID
inexistente; em Release vira nulo, em Debug dispara `jassert`):

1. `PluginEditor.cpp:774`: `addKnob("volumePhones", "VOLUME")` →
   `addKnob("reverbMix", "REVERB")` (renomear `phonesKnob` a gosto;
   posição na linha 1196 não muda).
2. Serigrafia: onde está `PHONES`/`VOLUME` desse knob, vira `REVERB`
   (o outro VOLUME, do MAIN OUTPUT, fica). Escala 0–10 como os demais
   contínuos; giro de 270° já é o padrão do `addKnob`.
3. Lista `variantB` (linha ~420): trocar `"volumePhones"` por
   `"reverbMix"` para manter a variante B do sprite nesse knob.
4. Tooltip/ajuda, se houver texto do phones: reverb de mola, 0 =
   desligado (bypass), padrão 0 — inclusive ao carregar preset de
   fábrica (que zera o reverb) e estado antigo (que carrega em 0).
5. Nada muda em presets/estado pelo editor: `captureCurrent`,
   baseline e "*" já enxergam `reverbMix` via APVTS.

## Arquivos alterados

- `Source/Engine.h` — `SpringReverb`, `Params::reverbMix`, mistura/
  bypass/gate na saída, limpeza em reset/CC120.
- `Source/PluginProcessor.cpp` — parâmetro `reverbMix` (sai
  `volumePhones`), leitura em `readParams`, comentário de estado.
- `Source/Presets.h` — tradução do legado em fábrica/usuário e
  rede de segurança em `applyPreset`.
- `tests/engine_test.cpp` — bloco de testes do ciclo 5.
- `demos/reverb-spring.wav` — demo A/B.
- `docs/ciclo5-reverb.md` — este documento.

Não tocado: editor, assets/render, `FactoryPresets.h` gerado.
