#!/usr/bin/env bash
# Prueba en PC sin mirar la pantalla: tools/pc.sh <nombre> <args del juego…>  -> work/fotos/<nombre>.png (hoja con las fotos)
cd "$(dirname "$0")/.."; n=$1; shift; export RM_PARTIDAS="$PWD/work/pruebas/$n/partidas"; mkdir -p "$RM_PARTIDAS"; export PATH=/c/msys64/ucrt64/bin:$PATH; rm -rf "work/fotos/$n"
timeout 170 ./build/pc/faraon.exe --rapido --salida "work/fotos/$n" "$@" > "work/fotos/$n.log" 2>&1; echo "salida $?"; tail -${LINEAS:-25} "work/fotos/$n.log" | cut -c1-330
py -3.12 - "$n" <<'P'
import sys,glob; from PIL import Image,ImageDraw
n=sys.argv[1]; f=sorted(glob.glob(f'work/fotos/{n}/*.bmp')); c=4 if len(f)>4 else 2; e=.5 if len(f)>4 else 1
if f:
    w,h=int(640*e),int(480*e); H=Image.new('RGB',(w*min(c,len(f)),h*((len(f)+c-1)//c)))
    for i,p in enumerate(f):
        m=Image.open(p).convert('RGB').resize((w,h)); ImageDraw.Draw(m).text((3,3),p[-10:-4],fill=(255,0,255)); H.paste(m,(i%c*w,i//c*h))
    H.save(f'work/fotos/{n}.png')
P
