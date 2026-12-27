#!/usr/bin/env bash
# Instala o Mr. M para o usuário atual: VST3 em ~/.vst3 e
# standalone em ~/.local/bin/mr-m. Sem sudo.
set -euo pipefail
cd "$(dirname "$0")"

mkdir -p "$HOME/.vst3" "$HOME/.local/bin"
rm -rf "$HOME/.vst3/Mr. M.vst3"
cp -r "Mr. M.vst3" "$HOME/.vst3/"
install -m 0755 "Mr. M" "$HOME/.local/bin/mr-m"
# Icone no menu (hicolor do usuario) + entrada .desktop
if [ -d icons/hicolor ]; then
  for sz in 16 24 32 48 64 128 256 512; do
    mkdir -p "$HOME/.local/share/icons/hicolor/${sz}x${sz}/apps"
    install -m 0644 "icons/hicolor/${sz}x${sz}/apps/mr-m.png" \
      "$HOME/.local/share/icons/hicolor/${sz}x${sz}/apps/mr-m.png"
  done
  mkdir -p "$HOME/.local/share/applications"
  cat > "$HOME/.local/share/applications/mr-m.desktop" <<DESKTOP
[Desktop Entry]
Type=Application
Name=Mr. M
Comment=Sintetizador virtual inspirado nos clássicos analógicos dos anos 70
Exec=$HOME/.local/bin/mr-m
Icon=mr-m
Terminal=false
Categories=AudioVideo;Audio;Music;
DESKTOP
fi

echo "Mr. M instalado:"
echo "  VST3:       $HOME/.vst3/Mr. M.vst3"
echo "  Standalone: $HOME/.local/bin/mr-m"
echo "Reescaneie os plugins VST3 na sua DAW."
