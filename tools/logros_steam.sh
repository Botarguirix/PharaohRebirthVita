#!/usr/bin/env bash
# Logros: copia de TU Steam la lista (nombres en ingles y japones) y baja de la CDN de Steam sus iconos, tal cual, a work/logros/
# Van a ux0:data/pharaorebirth/logros/ (los lee y convierte la consola). Son del juego: nunca al repositorio ni a un VPK publico.
cd "$(dirname "$0")/.."; D=work/logros; mkdir -p $D; S="${STEAM_DIR:-C:/Program Files (x86)/Steam}/appcache/stats/UserGameStatsSchema_441280.bin"
[ -f "$S" ] || { echo "falta $S: abre una vez el juego en Steam"; exit 1; }; cp "$S" $D/esquema.bin
for h in $(grep -aoE '[0-9a-f]{40}\.jpg' $D/esquema.bin | sort -u); do [ -s $D/$h ] || curl -sf --max-time 20 -A Mozilla/5.0 -o $D/$h "https://cdn.cloudflare.steamstatic.com/steamcommunity/public/images/apps/441280/$h" || echo "no bajo $h"; done
echo "$(ls $D/*.jpg | wc -l) iconos, $(du -ck $D/*.jpg | tail -1 | cut -f1) KB"
