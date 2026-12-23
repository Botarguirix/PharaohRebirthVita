#!/usr/bin/env bash
# Recorre todas las salas en PC: tools/recorrido.sh [cuadros=120] [escenas="7 8 … 16"] -> work/recorrido/<escena>.log y una hoja de fotos por escena
# Cada sala recarga la fase (LIMPIA) para que un jefe que quede vivo no estropee las siguientes.
cd "$(dirname "$0")/.."; export PATH=/c/msys64/ucrt64/bin:$PATH; n=${1:-120}; esc=${2:-7 8 9 10 11 12 13 14 15 16}; D=work/recorrido; mkdir -p $D
uno(){ e=$1; n=$2; D=${DIR:-work/recorrido}; mkdir -p $D; export RM_PARTIDAS="$PWD/work/pruebas/rec$e/partidas"; [ -d "$RM_PARTIDAS" ] || { mkdir -p "work/pruebas/rec$e"; cp -r work/pruebas/sav/partidas "work/pruebas/rec$e/"; }
  printf 'FRAMES %s\n%s\nFOTOS\n%s\n' "$n" "${MODO-LIMPIA}" "${SALAS:-$e}" > $D/$e.tour; timeout ${TOPE:-580} ./build/pc/faraon.exe --rapido --salida $D/$e --tour $D/$e.tour --guion "30:aba,100:x,700:x,1000:x" > $D/$e.log 2>&1; echo "escena $e: salida $?, $(grep -c '\[ok\]' $D/$e.log) bien, $(grep -c 'lenta:' $D/$e.log) lentas, $(grep -c FALLA $D/$e.log) fallan"; }
export -f uno; printf '%s\n' $esc | xargs -P ${HILOS:-5} -I{} bash -c "uno {} $n"
py -3.12 - $esc <<'P'
import sys,glob,os; from PIL import Image,ImageDraw
for e in sys.argv[1:]:
    f=sorted(glob.glob(f'work/recorrido/{e}/*.bmp'),key=lambda p:[int(x) for x in os.path.basename(p)[:-4].replace('.','-').split('-')]); w,h,c=240,180,8
    for k in range(0,len(f),64):
        g=f[k:k+64]; H=Image.new('RGB',(w*c,h*((len(g)+c-1)//c)))
        for i,p in enumerate(g):
            m=Image.open(p).convert('RGB').resize((w,h)); ImageDraw.Draw(m).text((3,3),os.path.basename(p)[:-4],fill=(255,0,255)); H.paste(m,(i%c*w,i//c*h))
        H.save(f'work/recorrido/hoja_{e}_{k//64}.png')
P
