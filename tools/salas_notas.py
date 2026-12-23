#!/usr/bin/env python3
"""Apunta en la columna Notas de docs/SALAS.md lo visto en PC (work/recorrido/*.log). El estado solo lo cambia salas_md.py con registros de la consola."""
import re,glob,sys; sys.stdout.reconfigure(encoding="utf-8")
R={}
for f in glob.glob('work/recorrido/*.log'):
    for l in open(f,encoding='utf-8',errors='replace'):
        if m:=re.search(r'\d+/\d+ sala (\S+?): carga (\d+) ms.*?media ([\d.]+) ms',l): R[m[1]]='🖥️ PC: bien'
        elif m:=re.search(r'sala (\S+?): FALLA (.*)',l):
            q=re.search(r'puso: \((-?\d+),(-?\d+)\), camara \((-?\d+),(-?\d+)\)',m[2]); d=q and [int(x) for x in q.groups()]
            R[m[1]]='🖥️ PC: fuera del límite de la cámara (techo o macizo de roca)' if d and -32<=d[0]-d[2]<=672 else '🖥️ PC: la escena de la fase no deja llegar con el salto; probar jugando'
s=open('docs/SALAS.md',encoding='utf-8').read().split('\n'); n=0
for i,l in enumerate(s):
    c=[x.strip() for x in l.strip('|').split('|')] if l.startswith('| ') else []
    if len(c)>=7 and c[1] in R and (not c[6] or c[6].startswith('🖥️')): c[6]=R[c[1]]; s[i]='| '+' | '.join(c)+' |'; n+=1
open('docs/SALAS.md','w',encoding='utf-8',newline='\n').write('\n'.join(s))
from collections import Counter; print(n,'filas',Counter(R.values()))
