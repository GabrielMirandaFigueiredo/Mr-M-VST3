#!/usr/bin/env bash
# Gera o .deb e o tar.gz portátil do Mr. M para Linux.
# Uso: build-packages.sh <pasta-do-build> <versao> <pasta-de-saida>
# Espera em <pasta-do-build>: "Mr. M.vst3" (pasta) e "Mr. M" (standalone).
set -euo pipefail

BUILD_DIR="${1:?pasta do build}"
VERSION="${2:-0.7.0}"
OUT_DIR="${3:-.}"
mkdir -p "$OUT_DIR"
OUT_DIR="$(cd "$OUT_DIR" && pwd)"

VST3_SRC="$BUILD_DIR/Mr. M.vst3"
STANDALONE_SRC="$BUILD_DIR/Mr. M"
test -d "$VST3_SRC"
test -f "$STANDALONE_SRC"

WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT

# ---------- .deb ----------
PKG="$WORK/deb"
mkdir -p "$PKG/DEBIAN" "$PKG/usr/lib/vst3" "$PKG/usr/bin" \
         "$PKG/usr/share/applications" "$PKG/usr/share/doc/mr-m"
cp -r "$VST3_SRC" "$PKG/usr/lib/vst3/"
install -m 0755 "$STANDALONE_SRC" "$PKG/usr/bin/mr-m"
# Icones hicolor commitados no repo (ciclo 5; nao gerados no CI):
# rendicoes distintas por tamanho, incl. dedicados 16/24 e 32/48.
ROOT_DIR="$(cd "$(dirname "$0")/../.." && pwd)"
ICON_SRC="$ROOT_DIR/build/assets/icon/hicolor"
[ -d "$ICON_SRC" ] || ICON_SRC="$ROOT_DIR/assets/icon/hicolor"
for sz in 16 24 32 48 64 128 256 512; do
  mkdir -p "$PKG/usr/share/icons/hicolor/${sz}x${sz}/apps"
  install -m 0644 "$ICON_SRC/${sz}x${sz}/apps/mr-m.png" \
    "$PKG/usr/share/icons/hicolor/${sz}x${sz}/apps/mr-m.png"
done

cat > "$PKG/DEBIAN/control" <<EOF
Package: mr-m
Version: $VERSION
Section: sound
Priority: optional
Architecture: amd64
Depends: libasound2, libfreetype6, libx11-6, libxext6, libxinerama1, libxrandr2, libxcursor1, libgl1
Maintainer: Yaguareté Audio
Description: Mr. M - sintetizador VST3 inspirado nos classicos analogicos dos anos 70
 Plugin VST3 (3 osciladores, filtro ladder, modos Mono/Poly/Unison)
 e versao standalone. Instala o VST3 em /usr/lib/vst3 e o
 standalone como /usr/bin/mr-m.
EOF

cat > "$PKG/usr/share/applications/mr-m.desktop" <<'EOF'
[Desktop Entry]
Type=Application
Name=Mr. M
Comment=Sintetizador virtual inspirado nos clássicos analógicos dos anos 70
Exec=mr-m
Icon=mr-m
Terminal=false
Categories=AudioVideo;Audio;Music;
EOF

echo "Mr. M $VERSION — veja o README do repositório para o manual completo." \
  > "$PKG/usr/share/doc/mr-m/README.txt"

chmod 0755 "$PKG/DEBIAN"
find "$PKG" -type d -exec chmod 0755 {} +
dpkg-deb --build --root-owner-group "$PKG" "$OUT_DIR/Mr-M-Linux.deb"
echo "== Conteudo do .deb =="
dpkg-deb --contents "$OUT_DIR/Mr-M-Linux.deb"

# ---------- tar.gz portátil ----------
PORT="$WORK/Mr-M-Linux"
mkdir -p "$PORT"
cp -r "$VST3_SRC" "$PORT/"
install -m 0755 "$STANDALONE_SRC" "$PORT/Mr. M"
cp "$(dirname "$0")/install.sh" "$PORT/install.sh"
mkdir -p "$PORT/icons"
cp -r "$ICON_SRC" "$PORT/icons/hicolor"
chmod +x "$PORT/install.sh"
cat > "$PORT/LEIA-ME.txt" <<'EOF'
Mr. M para Linux (pacote portátil)

Instalação para o seu usuário (sem sudo):
  ./install.sh
Isso copia o plugin para ~/.vst3 e o standalone para ~/.local/bin/mr-m.

Ou manualmente: copie a pasta "Mr. M.vst3" para ~/.vst3 (ou /usr/lib/vst3
com sudo) e reescaneie os plugins na sua DAW.
EOF
tar -czf "$OUT_DIR/Mr-M-Linux.tar.gz" -C "$WORK" Mr-M-Linux
echo "== Conteudo do tar.gz =="
tar -tzf "$OUT_DIR/Mr-M-Linux.tar.gz"
ls -lh "$OUT_DIR"
