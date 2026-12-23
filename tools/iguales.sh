#!/usr/bin/env bash
# Comprueba que un cambio de velocidad no cambia el juego: tools/iguales.sh ref (antes) y tools/iguales.sh (despues, compara)
cd "$(dirname "$0")/.."; q=${1:-aho}; G=0:der:180,60:o:20,100:x,130:o:25,170:x,200:x,230:der:200,260:o:25,330:x,350:o:25,420:x,450:der:300,500:o:25,560:x,600:o:25,700:x,760:der:200,800:o:25,900:x; unset PR_DXT
u(){ for s in "$@"; do rm -rf work/pruebas/ig_$q$s; bash tools/pc.sh ig_$q$s --escena $s --pasos 1200 --guion $G --fotos 200,400,600,800,1000,1190 >/dev/null 2>&1; done; }
u 7 13 & u 9 14 18 & u 10 16 & u 11 15 8 & wait
[ $q = ref ] || for s in 7 8 9 10 11 13 14 15 16 18; do d=0; for f in work/fotos/ig_ref$s/*.bmp; do cmp -s $f work/fotos/ig_$q$s/$(basename $f) || d=$((d+1)); done; echo "escena $s: $d fotos distintas  $(grep ritmo work/fotos/ig_ref$s.log | tail -1 | grep -o 'logica [0-9.]* ms') -> $(grep ritmo work/fotos/ig_$q$s.log | tail -1 | grep -o 'logica [0-9.]* ms')"; done
