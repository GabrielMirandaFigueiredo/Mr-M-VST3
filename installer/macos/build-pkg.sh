#!/usr/bin/env bash
# Gera o instalador .pkg (e um .dmg contendo o .pkg) do Mr. M para macOS.
# Uso: build-pkg.sh <pasta-do-build> <versao> <pasta-de-saida>
# Espera em <pasta-do-build>: "Mr. M.vst3", "Mr. M.component" (AU, opcional)
# e "Mr. M.app" (standalone).
#
# IMPORTANTE: o pacote NÃO é assinado nem notarizado (sem conta Apple
# Developer). O Gatekeeper vai bloquear a primeira abertura; o usuário
# precisa abrir com botão direito -> Abrir, ou liberar em
# Ajustes do Sistema -> Privacidade e Segurança.
set -euo pipefail

BUILD_DIR="${1:?pasta do build}"
VERSION="${2:-0.7.0}"
OUT_DIR="${3:-.}"
mkdir -p "$OUT_DIR"
OUT_DIR="$(cd "$OUT_DIR" && pwd)"

test -d "$BUILD_DIR/Mr. M.vst3"
test -d "$BUILD_DIR/Mr. M.app"

WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT
ROOT="$WORK/root"
mkdir -p "$ROOT/Library/Audio/Plug-Ins/VST3" "$ROOT/Applications"
cp -R "$BUILD_DIR/Mr. M.vst3" "$ROOT/Library/Audio/Plug-Ins/VST3/"
cp -R "$BUILD_DIR/Mr. M.app" "$ROOT/Applications/"
# Icone do bundle: gerado pelo JUCE (ICON_BIG/ICON_SMALL no CMake) a
# partir dos PNGs commitados em assets/icon/; master full-bleed p/ a
# mascara do Dock em assets/icon/icon-macos-1024.png (+ mr-m.icns).
# Nao sobrescrever o bundle aqui (assinatura/identidade); so conferir.
if ls "$ROOT/Applications/Mr. M.app/Contents/Resources/"*.icns >/dev/null 2>&1; then
  echo "Icone do bundle: $(ls "$ROOT/Applications/Mr. M.app/Contents/Resources/"*.icns)"
else
  echo "AVISO: nenhum .icns no bundle do standalone (conferir ICON_BIG no CMake)"
fi
if [ -d "$BUILD_DIR/Mr. M.component" ]; then
  mkdir -p "$ROOT/Library/Audio/Plug-Ins/Components"
  cp -R "$BUILD_DIR/Mr. M.component" "$ROOT/Library/Audio/Plug-Ins/Components/"
fi

# --identifier mantido no valor historico: e a identidade do pacote
# nos recibos do macOS (upgrade/desinstalacao), nao o nome exibido.
# O fabricante exibido vem do COMPANY_NAME no CMakeLists.txt.
pkgbuild --root "$ROOT" \
  --identifier com.gabriel.mrm \
  --version "$VERSION" \
  --install-location / \
  "$OUT_DIR/Mr-M-macOS.pkg"

echo "== Conteudo do .pkg =="
pkgutil --payload-files "$OUT_DIR/Mr-M-macOS.pkg" || true

# .dmg contendo o .pkg + instrucoes
DMG_DIR="$WORK/dmg"
mkdir -p "$DMG_DIR"
cp "$OUT_DIR/Mr-M-macOS.pkg" "$DMG_DIR/"
cat > "$DMG_DIR/LEIA-ME.txt" <<'EOF'
Mr. M para macOS

1. Abra o Mr-M-macOS.pkg e siga o instalador. Ele instala:
   - VST3 em /Library/Audio/Plug-Ins/VST3
   - AU em /Library/Audio/Plug-Ins/Components
   - Standalone em /Applications

2. Este instalador NÃO é assinado nem notarizado pela Apple, então o
   macOS pode bloquear a primeira abertura. Se acontecer: clique com o
   botão direito no arquivo -> Abrir, ou libere em Ajustes do Sistema ->
   Privacidade e Segurança -> "Abrir mesmo assim".

3. Reescaneie os plugins na sua DAW e insira o "Mr. M".
EOF
hdiutil create -volname "Mr. M" -srcfolder "$DMG_DIR" -ov -format UDZO \
  "$OUT_DIR/Mr-M-macOS.dmg"
ls -lh "$OUT_DIR"
