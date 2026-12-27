#!/usr/bin/env bash
# Instala o Mr. M para o usuário atual: VST3 em ~/.vst3 e
# standalone em ~/.local/bin/mr-m. Sem sudo.
set -euo pipefail
cd "$(dirname "$0")"

mkdir -p "$HOME/.vst3" "$HOME/.local/bin"
rm -rf "$HOME/.vst3/Mr. M.vst3"
cp -r "Mr. M.vst3" "$HOME/.vst3/"
install -m 0755 "Mr. M" "$HOME/.local/bin/mr-m"

echo "Mr. M instalado:"
echo "  VST3:       $HOME/.vst3/Mr. M.vst3"
echo "  Standalone: $HOME/.local/bin/mr-m"
echo "Reescaneie os plugins VST3 na sua DAW."
