#!/bin/bash
# Remove só o Uma Companions. O Geode e os outros mods ficam.
# Uso: ./desinstalar_linux.sh "/caminho/para/Geometry Dash"
set -e
if [ ! -f "$1/GeometryDash.exe" ]; then
  echo "Informe a pasta do jogo: ./desinstalar_linux.sh \"/caminho/para/steamapps/common/Geometry Dash\""; exit 1
fi
rm -f "$1/geode/mods/lucas.umacompanions.geode"
echo "Removido. O Geode continua instalado, e seu progresso não foi afetado."
