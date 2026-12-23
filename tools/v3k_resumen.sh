#!/usr/bin/env bash
# Prueba en Vita3K: tools/v3k_resumen.sh SEGUNDOS "args de prueba" -> work/fotos/v3k.png y el registro
cd "$(dirname "$0")/.."; A=work/vita3k/almacen/ux0/data/pharaorebirth; mkdir -p $A; rm -f $A/0*.bmp; echo "$2" > $A/prueba.txt
for n in ${V3K_VENTANA//,/ }; do rm -f "work/fotos/ven_$n.png"; done  # que no se cuelen fotos de otra prueba
pwsh -NoProfile -File tools/vita3k.ps1 -Vpk ${VPK:-build/vita/pharaorebirth.vpk} -TitleId PHRB00001 -Carpeta pharaorebirth -Segundos $1 -Motor ${MOTOR:-Vulkan} > work/v3.txt 2>&1
cut -c1-330 $A/registro.txt | tail -${L:-40}; grep -a '|C|\||E|' work/vita3k/salida.log | sort | uniq -c | sort -rn | head -5 | cut -c1-220
py -3.12 - <<'P'
import glob; from PIL import Image
f=sorted(glob.glob('work/vita3k/almacen/ux0/data/pharaorebirth/0*.bmp'))[:8]
if f:
    H=Image.new('RGB',(960,272*((len(f)+1)//2)))
    for i,p in enumerate(f): H.paste(Image.open(p).convert('RGB').resize((480,272)),(i%2*480,i//2*272))
    H.save('work/fotos/v3k.png'); print(len(f),'fotos')
P
