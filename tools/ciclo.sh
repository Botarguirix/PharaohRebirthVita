#!/usr/bin/env bash
# Una prueba en la consola: tools/ciclo.sh <nombre> "<prueba.txt>" "<tour.txt>" <paso...>   (pasos de vita_pasos.sh: w20 cap:x CROSS…)
# El agente no repite una subida identica (misma ruta y contenido) aunque el archivo ya no este: de ahi la marca #hora
# Pone los archivos de prueba, lanza, hace los pasos, cierra, retira los archivos y deja el registro en work/vita_<nombre>.txt
cd "$(dirname "$0")/.."; . tools/local.env; n=$1; P=$2; T=$3; shift 3; D=$VITA_DATA; p=$(pwd -W); W="/mnt/${p:0:1}"; W="${W,,}${p:2}"; s=$(date +%H%M%S)
va(){ tools/va.sh "$@" </dev/null; }; ok(){ grep -q '"complete": *true\|"status": *"ok"\|"status": *"accepted"' || echo "FALLA $1"; }
va app close "$TITLE_ID" >/dev/null; sleep 2
pon(){ [ -n "$2" ] || return; printf '%s #%s\n' "$2" "$s" > "work/$1"; va fs upload --yes "$W/work/$1" "$D/$1" | ok "subir $1"; }
pon prueba.txt "$P"; pon tour.txt "$T"
va app launch "$TITLE_ID" | ok lanzar
bash ../_VitaComun/herramientas/vita/vita_pasos.sh . "$@" | sort | uniq -c
va app close "$TITLE_ID" | ok cerrar; sleep 3
[ -n "$P" ] && va fs move --yes "$D/prueba.txt" "$D/prueba_$s.old" | ok "retirar prueba"
[ -n "$T" ] && va fs move --yes "$D/tour.txt" "$D/tour_$s.old" | ok "retirar tour"
va fs move --yes "$D/registro.txt" "$D/reg_$s.txt" | ok "mover registro"; va fs download "$D/reg_$s.txt" "$W/work/vita_$n.txt" | ok "bajar registro"; wc -l "work/vita_$n.txt"
