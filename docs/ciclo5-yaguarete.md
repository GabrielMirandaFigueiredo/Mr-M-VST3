# Ciclo 5 — fabricante "Yaguareté Audio" (frente metadados)

Decisão do Gabriel (27/12/2026, 18h10 -03): o fabricante exibido na DAW
passa de "Gabriel" para **Yaguareté Audio**. Sem push nesta frente.

## Onde mudou

| Arquivo | Mudança |
|---|---|
| `CMakeLists.txt` | `COMPANY_NAME "Gabriel"` → `"Yaguareté Audio"`; adicionado `BUNDLE_ID "com.Gabriel.MrM"` explícito (ver compatibilidade) |
| `installer/windows/MrM.iss` | `AppPublisher=Gabriel Miranda Figueiredo` → `Yaguareté Audio` |
| `installer/linux/build-packages.sh` | `Maintainer: Gabriel Miranda Figueiredo` → `Yaguareté Audio` (campo `Maintainer` do .deb) |
| `installer/macos/build-pkg.sh` | só comentário explicando por que o `--identifier` NÃO muda |
| `README.md` | intro: "O **Mr. M**, da **Yaguareté Audio**, é…" |
| `docs/index.html` | rodapé: "Mr. M, da Yaguareté Audio, é um projeto independente…" |

Não existiam `COMPANY_WEBSITE`/`COMPANY_EMAIL` no CMake — continuam
ausentes (nada inventado); no `moduleinfo.json` URL/E-Mail seguem vazios.
URLs do GitHub (`GabrielMirandaFigueiredo/Mr-M-VST3`) são o endereço do
repositório, não o fabricante — mantidas. Workflows em `.github/` e
`installer/linux/install.sh` não mencionavam fabricante.

## Compatibilidade (projetos antigos)

Mantidos intactos: nome do plugin "Mr. M", versão 0.7.2,
`PLUGIN_CODE Mnmg`, `PLUGIN_MANUFACTURER_CODE Gabr`, IDs de estado.

- **VST3**: o CID deriva só dos códigos, não do `COMPANY_NAME`
  (`jucePluginId(ManufacturerCode, PluginCode)` no JUCE). Antes e depois:
  `ABCDEF019182FAEB476162724D6E6D67` (…`47616272`="Gabr", `4D6E6D67`="Mnmg").
  Projeto antigo encontra o plugin pelo CID — carrega normalmente.
- **AU (macOS)**: identidade é tipo/subtipo/fabricante
  (`aumu`/`Mnmg`/`Gabr`) — inalterada.
- **BUNDLE_ID**: sem fixar, o JUCE derivaria do `COMPANY_NAME`
  (`com.Yaguareté Audio.MrM`, com espaço e acento — inválido, com warning
  do próprio JUCE). Fixado em `com.Gabriel.MrM`, o valor histórico, para
  não mudar a identidade do bundle no macOS. Idem o `--identifier
  com.gabriel.mrm` do .pkg (identidade nos recibos do macOS; mudá-lo
  quebraria upgrade/desinstalação) e o `AppId` GUID do Inno Setup.
- **Risco residual honesto**: o nome do fabricante exibido muda
  ("Gabriel" → "Yaguareté Audio"). DAWs que agrupam/filtram por fabricante
  mostram o Mr. M sob o novo nome após re-scan; favoritos/atalhos que
  guardem o caminho "fabricante/nome" podem precisar ser refeitos.
  Isso é cosmético — não afeta carregamento de projeto, que usa o CID.

## Evidência (build de conferência)

`cmake -S . -B build` + `cmake --build build --target MrM_VST3 -j2`
(exit 0; ~11 min por CPU compartilhada com render Blender de outra frente).
`build/MrM_artefacts/Release/VST3/Mr. M.vst3/Contents/Resources/moduleinfo.json`:

- `"Factory Info": { "Vendor": "Yaguareté Audio", … }` — UTF-8 correto
  (bytes `Yaguaret\xc3\xa9 Audio`, conferido em Python).
- CIDs idênticos aos de antes da troca (acima).
- No binário `.so`, a string do fabricante está em UTF-8 correto.

### ⚠️ Mojibake no vendor das Classes do moduleinfo.json

Nas duas entradas de `"Classes"`, o helper do JUCE que gera o
`moduleinfo.json` duplica a codificação do acento:
`"Vendor": "Yaguaretￃﾩ Audio"` (bytes `ef bf 83 ef be a9` em vez de
`c3 a9`). É bug do gerador do JUCE 8.0.9 com fabricante não-ASCII, não
deste projeto; o binário e o Factory Info estão corretos.

Impacto prático: DAWs que leem o `moduleinfo.json` no scan rápido
(ex.: Cubase/Nuendo) podem exibir o fabricante das classes com o acento
quebrado; DAWs que escaneiam o binário (ex.: REAPER) recebem UTF-8
correto. Não afeta carregamento de projeto.

Decisão para o Gabriel/Tito na rodada final, duas opções:
1. **Manter "Yaguareté Audio"** no `COMPANY_NAME` (estado atual) e aceitar
   o mojibake cosmético no moduleinfo; ou
2. `COMPANY_NAME "Yaguarete Audio"` (sem acento só nos metadados do
   plugin), mantendo o acento em README, instaladores e página — some o
   mojibake em qualquer DAW.

## Não tocado

`Source/PluginEditor.*`, `assets/`, `tools/render_*.py`, motor
(`Source/Engine.h` etc.), versão, códigos. Nenhum commit/push.
