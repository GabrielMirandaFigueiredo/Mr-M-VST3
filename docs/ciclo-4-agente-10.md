# Ciclo 4 — Agente 10 (JUIZ 3, critério +200%, máximo): veredito

## VEREDITO: REPROVADO ❌ (no critério máximo; todos os P0 do ciclo 3 fechados)

Método independente: `painel-ciclo4-teste.png` (1280×760, md5
`710628dcb194def68ca9c985a7c5f8ef`) + modos 1/2 lidos a 100% e em
crops 300–400% PIL/NEAREST em `/tmp/j10c4/` (OSC/MIXER, CONTROLLERS,
MODIFIERS, OUTPUT, rodas/GLIDE, plaqueta, teclas, knobs isolados),
medições próprias de pixel/cor/bbox/diff; referência frontal
`image-86e6b306.png` e dossiês `referencias-visuais.md` /
`referencias-sonoras.md`; relatórios do ciclo 4 (agentes 4, 3, 1, 2, 7)
e meu veredito do ciclo 3 conferidos item a item. Som:
`./build/engine_test` rodado por mim (**84/84 ok, exit 0**), demos
01–06 medidas (48 kHz estéreo, pico 0,891 nas seis), código de
phones/A-440/automação conferido (`Source/Engine.h:135-162,589-600`).
**Limite declarado: sem audição humana** — som por
especificação/medição/comportamento. Nenhum código editado; sem
repo/push/publicação/.vst3 do Windows.

**Exceção de Gabriel aplicada:** a plaqueta lê "Mr. M" sem
"moog"/"MUSIC INC."/"minimoog" por copyright — intencional, **não**
conta contra; julguei só o acabamento da plaqueta. Projeto/plugin não
renomeados idem.

Resumo: o ciclo 4 fechou os cinco P0 do ciclo 3 — tampas de alumínio
torneado, madeira nogueira escura, rodas-cilindro, MODE em tamanho de
rocker e, sobretudo, o VOLUME do PHONES fora da saída principal. A
100% é o painel mais convincente dos quatro ciclos. Mas meu critério
não mudou: *idêntico ao Model D vintage, qualquer divergência
perceptível reprova* — e restam divergências perceptíveis a 200–300%
(rockers ainda bicolores chapados, teclas-clone, plaqueta vetor
limpo, serigrafia de fonte do sistema), duas de layout assumidas sem
correção (alturas até 1,4 pp fora da foto; passo de fileiras 88/102)
e incertezas sonoras abertas. Aprovar seria baixar o critério que
reprovou o ciclo 3 pelos mesmos itens P1. Como não há ciclo 5, a
lista final é registro do que separa o resultado do idêntico.

## P0 do ciclo 3 — conferência

| # | Item ciclo 3 | Estado ciclo 4 (evidência minha) |
|---|---|---|
| 1 | Tampas domo de pérola sem escovado radial; saia do seletor com raios; ponteiro cunha | ✅ fechado. Máximo de luminância medido 219–223 (CUTOFF/FREQUENCY-2/WAVE3), abaixo da tecla branca (mediana #EAE8DF); a 300–400% lê cone torneado com estrias radiais + sulcos concêntricos e quadrantes escuros, sem mancha de domo. Facetas do seletor viraram brilho sutil (sem spokes); ponteiro triangular fino em prata envelhecida. Ressalva menor: a 400% o grão das estrias lê um pouco "areia" e a mediana (~115–121) é mais escura que o prata claro da frontal bem iluminada — compromisso declarado do agente 1, não reprova sozinho |
| 2 | Madeira clara laminada, poros em fileira, cheeks chapadas | ⚠️ quase. Mediana da faixa #785232 (era #B0743D), testeira/cheeks na mesma família escura/fria; poros em fileira sumiram; cheeks com planos, chanfro e sombra projetada. Mas: (a) a 300% o veio ainda é esticado horizontal tipo streak, com bandas longas regulares — lê madeira desenhada, não nogueira fotografada; (b) escureceu além da referência: a faixa da frontal mede ~(168,133,127) e a testeira (189,112,47) — o plugin ficou visivelmente mais escuro/frio que a foto-alvo (o agente 3 registrou o risco: "+8% se o juiz pedir mais clara"; peço — é divergência perceptível a 100% lado a lado) |
| 3 | Rodas-cápsula quadriculadas; GLIDE/DECAY pastilhas; jacks hexagonais cartoon | ✅ fechado no essencial. Rodas: cilindro que afunila e escurece até a fenda (ponta medida (48,50,54) vs. centro (166,162,155)), estrias só horizontais irregulares, sem grade, sem tracinhos de centro, ponto Ø~4,5 nos lugares certos. GLIDE/DECAY em 45×16 no mesmo plástico dos rockers. Jacks com porca de cantos gastos e furo profundo; o hexágono ainda se lê a 300%, mas como porca, não desenho. Ressalva: a face da roda é o elemento mais claro do painel esquerdo, mais branca que o disco cinza knurled da frontal |
| 4 | MODE botões de UI 50×22 glossy maiores que rockers | ✅ fechado. Bbox medido do MONO aceso: x=34–78, y=295–310 = **45×16, idêntico ao rocker** OSCILLATOR MODULATION (x=136–180, y=124–139); plástico acetinado fosco, sem gloss; diff entre modos confinado aos botões (1867 px, bbox y=293–313 nos dois modos). Resta ser o único texto sobre plástico do painel — inerente à única adição permitida, não reprova |
| 5 | VOLUME PHONES alterando a saída principal (+25%) | ✅ fechado, verificado no código e no teste. `outputGain()` (`Engine.h:158-162`) é só POWER/MAIN OUTPUT ? VOLUME principal : 0; `volumePhones` deliberadamente ignorado com o porquê documentado. Testes rodados por mim: phones 0,0/0,4/1,0 → saída idêntica (max diff 0,0000), phones 0 não silencia (pico 0,8079), sem +25% (razão RMS 1,0000), girar no meio da nota = diff 0. A-440 idem: silêncio exato com POWER/MAIN OUTPUT/volume principal zerados, 440,0000 Hz, RMS 0,1059 no máximo, phones 0 não silencia o tom (0,1498). O knob gira e salva/restaura, sem efeito no áudio renderizado — semântica correta do jack de fone numa saída única |

## P1 do ciclo 3 — conferência

| Item | Estado ciclo 4 |
|---|---|
| Rockers bicolores / azul ciano / laranja B alto / riscos diagonais | ⚠️ melhor, não fechado. Medianas minhas: azul (117,146,155) — saiu do ciano pálido #8AB6BF, mas ainda é azul-acinzentado claro e uniforme; laranja (222,97,31), B=31 dentro do dossiê. Riscos diagonais sumiram. Porém a 300% cada rocker ainda lê **duas metades chapadas** separadas por emenda reta central (laranja, azul e branco GLIDE/DECAY idem): o gradiente de inclinação é fraco demais para ler peça rígida inclinada em recesso como na frontal |
| Piloto LED | ⚠️ melhor: centro medido (119,29,12), vermelho profundo com núcleo deslocado. A 300% ainda lê ponto vermelho saturado e redondo demais vs. lente vintage fosca da foto |
| PHONES donut | ⚠️ melhor: aro redondo fino com sulco e furo profundo; a 300% o aro ainda é anel metálico liso e simétrico demais ("donut fino"), sem o desgaste/irregularidade do jack real |
| Serigrafia genérica grande | ⚠️ melhor: títulos 15, rótulos 8,5/8,0, condensada 0,90, tinta gasta — a 100% o painel respira como o original. A 300% continua sendo a sans do sistema condensada (glifos DejaVu aqui, Segoe UI no Windows do Gabriel): forma de letra genérica, não a grotesca da serigrafia vintage |
| Símbolos de pulso | ✅ fechado: traço fino 0,8 px, pulsos centrados com platôs 50/29/15% distinguíveis a 100% e 300%; tri-serra × serra × invertida com silhuetas distintas; sem "fL"/pilha |
| Respiros: "200−5", linha MIXER no "2", dígitos 1/2 na coluna MIXER, apóstrofos, "LO" | ✅ fechado: "200" e "5" separados nas duas fileiras de MODIFIERS (crop 300%); linhas da direita do MIXER terminam antes do numeral "2"; "1"/"2" dentro da coluna MODIFIERS, entre divisória e rocker, sem tocar WHITE/PINK; apóstrofos menores/rebaixados; tick não atravessa o "LO" |
| Teclas-clone / chanfro | ⚠️ melhor, não fechado. Pretas 21–22 px a y=620 (18 teclas, 52–53% do passo), frente trapezoidal com aresta gasta, variação por tecla, sem risquinhos verticais; brancas com separadores legíveis e mediana #EAE8DF. Mas a 300% as pretas ainda leem **retângulos-clone de topo plano** com degradê longitudinal quase idêntico e frente como faixa horizontal — o topo inclinado/chanfro lateral do original não se forma; brancas com degradê vertical clonado tecla a tecla |
| Plaqueta vetor limpo | ⚠️ melhor, não fechado (texto "Mr. M" fora de julgamento). Lê "Mr. M" a 100% e 300%, caixa/posição certas, grão e manchas entraram. A 300% as letras seguem **vetor perfeito** — traço monoline uniforme, terminais limpos, branco-creme homogêneo — sobre fundo quase chapado; a plaqueta da foto é acetinada, gasta e com tinta irregular. É o material mais "novo" do painel |
| Alturas 1,4 pp / passo 88/102 | ❌ inalterados por decisão documentada (agente 3 §6): testeira 48/painel 312/faixa 124/teclado 244/base 32 px vs. foto 7,7/39,7/17,4/32,3/2,9%; fileira 3 cai 14 px. Entendo o compromisso (respiros §7.5), mas neste critério divergência assumida continua divergência perceptível lado a lado |
| Desgaste "textura gerada" | ⚠️ melhor e mais equilibrado (madeira, painel sem vinheta — topo/base medidos ~(52,56,62)/(50,54,59), teclas, plaqueta e tampas agora têm desgaste). A 300% ainda se lê geração: veio em streak, grão uniforme do plástico, letras perfeitas da plaqueta. Determinístico: md5 do teste = agente 2, modos diferem só nos botões MODE |

## P2 sonoro — julgamento explícito

O agente 4 revisou cada incerteza sem inventar: contour 6,31 oitavas
**fechado com evidência primária** (calibração do service manual
§5.17: 440 Hz → ~35 kHz; teste 6,3137) e vazamento da mod wheel
**fechado como decisão** (service manual §5.37 exige nenhuma
modulação evidente) — aceito os dois. Seguem **abertos e honestamente
documentados**: LO −48 vs −60 st, pulso largo 29% vs 35%, tapers sem
mapa confiável, amplitudes por forma de onda sem medição de unidade
real, nota de referência do keyboard control arbitrária, glide tau RC
vs taxa por oitava, drift de aquecimento ausente. Somam-se os extras
só de automação (`drift` 2,5 cents ligado, `legato`, `velocity`,
`unisonDetune` — defaults fiéis, invisíveis no painel, sem
`skin`/`lfoRate` em lugar nenhum além de comentários de migração).

**Neste critério, documentação honesta não basta para aprovar.**
Ela é exatamente o comportamento certo — inventar valores seria pior
— mas "idêntico" não se afirma com escolhas arbitrárias abertas nem
com parâmetros que o instrumento não tem, por mais fiéis os defaults.
Num critério de produto ("fiel ao original dentro do verificável"),
eu aprovaria com essas ressalvas listadas. No critério +200% que me
foi dado, reprova. Registro também o limite: sem audição humana,
nenhum veredito meu sobre timbre vale como ouvido — só
especificação, medição e comportamento (84/84 testes, demos sãs,
entrada externa/OVERLOAD/A-440/phones corretos).

## Lista final do que separa do "idêntico" (registro, sem ciclo 5)

**P1 — perceptível a 100–300%:**
1. Madeira escura/fria além da foto-alvo (faixa #785232 vs. ~(168,133,127)
   da frontal) com veio em streak horizontal a 300%.
2. Rockers ainda duas metades chapadas com emenda reta (azul
   (117,146,155) uniforme); piloto ponto vermelho saturado; PHONES
   anel metálico liso simétrico.
3. Teclas pretas retângulos-clone de topo plano; brancas com degradê
   clonado; plaqueta "Mr. M" em vetor perfeito sobre fundo quase
   chapado (acabamento, não o texto).
4. Serigrafia em sans do sistema condensada — glifo genérico a 300%,
   e dependente do sistema operacional.
5. Alturas até 1,4 pp fora da foto; passo de fileiras 88/102
   (compromisso documentado, não corrigido).

**P2 — fidelidade sonora fina:**
6. LO, pulso largo, tapers, amplitudes, referência do keyboard
   control, glide por oitava, drift de aquecimento — abertos e
   documentados; extras de automação além da única adição permitida.

## Conclusão

REPROVADO no critério +200% (máximo), com os cinco P0 do ciclo 3
fechados e verificados por medição própria — inclusive o funcional
(phones fora da saída principal, diff 0,0000) e o MODE em 45×16
idêntico ao rocker. O ciclo 4 é o melhor estado do projeto: estrutura,
comportamentos, respiros, símbolos e materiais convincentes a 100%,
84/84 testes, plaqueta "Mr. M" conforme a decisão de Gabriel. O que
reprova é o mesmo que reprovou o ciclo 3, em grau menor: acabamento
fino perceptível a 200–300%, layout assumido fora da foto e
incertezas sonoras abertas. É um Minimoog convincente e íntegro —
não é idêntico ao Model D vintage, e neste critério isso decide.
