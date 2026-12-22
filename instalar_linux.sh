#!/bin/bash
# Instalador do Uma Companions (Geometry Dash + Geode) para Linux/Steam Deck (Proton).
# Uso: ./instalar_linux.sh            (procura o jogo sozinho)
#      ./instalar_linux.sh "/caminho/para/Geometry Dash"
set -e
cd "$(dirname "$0")"
GAME="$1"
if [ -z "$GAME" ]; then
  for base in "$HOME/.steam/debian-installation" "$HOME/.steam/steam" "$HOME/.local/share/Steam" \
              "$HOME/.var/app/com.valvesoftware.Steam/.local/share/Steam"; do
    libs="$base/steamapps/libraryfolders.vdf"
    cands="$base/steamapps/common/Geometry Dash"
    if [ -f "$libs" ]; then
      while read -r p; do cands="$cands"$'\n'"$p/steamapps/common/Geometry Dash"; done \
        < <(grep -oP '"path"\s+"\K[^"]+' "$libs")
    fi
    while read -r c; do
      if [ -f "$c/GeometryDash.exe" ]; then GAME="$c"; break 2; fi
    done <<< "$cands"
  done
fi
if [ -z "$GAME" ] || [ ! -f "$GAME/GeometryDash.exe" ]; then
  echo "Não encontrei o Geometry Dash. Rode de novo passando a pasta do jogo:"
  echo "  ./instalar_linux.sh \"/caminho/para/steamapps/common/Geometry Dash\""
  exit 1
fi
echo "Jogo encontrado em: $GAME"
if [ -f "$GAME/Geode.dll" ]; then echo "O Geode já está instalado: mantendo o seu."
else cp arquivos/Geode.dll arquivos/GeodeUpdater.exe arquivos/XInput1_4.dll "$GAME/"; echo "Geode 6.1.0 instalado."; fi
mkdir -p "$GAME/geode/mods"
cp arquivos/geode/mods/lucas.umacompanions.geode "$GAME/geode/mods/"
echo
echo "Instalado! No Linux, confira a opção de inicialização:"
echo "  Steam > Geometry Dash (botão direito) > Propriedades > Geral > Opções de inicialização:"
echo
echo '      WINEDLLOVERRIDES="xinput1_4=n,b" %command%'
