# Reverb de mola v2 — mais qualidade, mais longo (candidata, sem push)

Pedido do Gabriel em 27/12/2026 20h47: ele não gostou muito do timbre
do tanque do ciclo 5 (RT60 ≈ 2,5 s) e pediu mais qualidade e mais longo.

## O que mudou (`Source/Engine.h`, `SpringReverb`)

- **4 molas** (eram 3), tempos incomensuráveis 29,3/36,7/44,9/53,1 ms.
- **Decay mais longo**: RT60 alvo 4,2/3,8/3,4/3,0 s por mola, com
  compensação das perdas dos filtros do laço. Medido com burst:
  RMS da cauda cai ~8–10 dB a cada 0,5 s (RT60 efetivo ≈ 3,5–4 s,
  contra ~1,5–2 s efetivos do tanque anterior).
- **Dispersão mais fina**: 7 allpasses por mola (eram 5), atrasos
  menores e g 0,42–0,55 (era 0,58–0,66) — drip/chirp sem as
  ressonâncias estreitas que soavam a sino digital.
- **Amortecimento por mistura**, não filtro em série no laço: com
  voltas de ~30 ms, um passa-baixas em série comia dezenas de dB/s
  nos médios (medido). Perda limitada por volta nos agudos +
  subtração de fração do grave extremo (cauda longa sem lama).
- **Pré-delay ~16 ms + difusão de entrada** (2 allpasses curtos):
  separa o ataque seco da primeira chegada da mola.
- **Saída em 2 taps por mola**: reflexões iniciais mais densas.
- **Transdutor** com saturação suave (tanh) e banda 140 Hz–6,5 kHz.
- Ganho de retorno recalibrado: `kReverbMaxWetGain` 0,62 → 0,58.
- Acoplamento de amplitude entre molas foi testado e **descartado
  por medição**: vazava energia a cada volta e o RT60 desabava
  para ~1 s.

Mix 0 continua bypass exato; knob, parâmetro `reverbMix`, presets e
estado antigo intactos. CPU: 4 molas × 7 allpasses + difusão, tudo
O(1) por amostra, sem alocação no process.

## Demos A/B (`demos/reverb-ab/`, mesma frase, ganho fixo)

Frase: arpejo staccato + notas longas, 10 s, mix 30/60/90%.

| arquivo | pico | cauda 6–7 s | cauda 8–9 s |
|---|---|---|---|
| atual-mix30 | 0,368 | 0,00654 | 0,00002 |
| novo-mix30 | 0,392 | 0,00381 | 0,00015 |
| atual-mix60 | 0,386 | 0,01740 | 0,00007 |
| novo-mix60 | 0,443 | 0,01037 | 0,00044 |
| atual-mix90 | 0,434 | 0,03150 | 0,00013 |
| novo-mix90 | 0,510 | 0,01894 | 0,00081 |

Leitura: o tanque novo tem cauda inicial menos explosiva e muito
mais longa (6× mais energia em 8–9 s no mix 90). Quem julga o
timbre é o Gabriel, de ouvido.

Ferramenta reproduzível: `tools/reverb_ab.cpp`
(`reverb_ab <pasta> <prefixo>`).

## Testes

`tests/engine_test.cpp`: bloco do reverb atualizado para o decay
novo (cauda viva em 1,5 s e 3 s, −48 dB em ~5 s), mantidos bypass
exato, drip, consistência entre sample rates, teto 0,99 com
feedback no máximo, POWER/CC120/knob fechado matando a cauda.
