#!/usr/bin/env bash
# Prueba de un jefe en PC: tools/jefe.sh <nombre> <escena> <x:y inicio> <oi del jefe> <paso en que se le quita la vida> [mas args]
# Carga la partida de work/pruebas/sav, va a la escena con MODS, coloca al jugador, salta dialogos, le rellena la vida y anda y ataca.
cd "$(dirname "$0")/.."; n=$1 e=$2 p=$3 j=$4 q=$5; shift 5; mkdir -p work/pruebas/$n; [ -d work/pruebas/$n/partidas ] || cp -r work/pruebas/sav/partidas work/pruebas/$n/
ir="1300:select,1310:arr,1320:der:4:10:$((e-7)),1450:x"; [ $e = 7 ] && ir="1300:der"
PR_MIRA=${MIRA:-$j} PR_CADA=${CADA:-300} LINEAS=1 bash tools/pc.sh $n --salta --pasos ${PASOS:-9000} --guion "30:aba,100:x,700:x,1000:x,$ir,${GUION:-2300:der:200:400:3,2300:c:6:24:260}" --tele "${TELE:-1900:$p:45}" --pon "1500:50:-1:100:5:3000,$q:$j:18:9999:60:${GOLPES:-2}" ${LISTA:+--lista $LISTA} --fotos ${FOTOS:-1890,1960,2300,2600,3000,3500,4000,4500,5500,6500,7500,8990} "$@"
grep "escena\] [0-9]* [a-z]\|error\|sin hacer\|mira\]" work/fotos/$n.log | grep -v "6:-9" | cut -c1-${ANCHO:-200} | tail -${COLA:-14}
