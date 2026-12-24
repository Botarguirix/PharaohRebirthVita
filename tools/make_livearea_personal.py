# LiveArea personal con las imagenes del usuario: py tools/make_livearea_personal.py ICONO(128x128) LOGO(960x544) ESCENA(960x544)
# Sale en vita/sce_sys_personal/ (fuera de git y del VPK publico: -DPUBLICO=1). PNG de 8 bits con paleta entera, si no la Vita da 0x8010113D.
import os,sys
from PIL import Image
S=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','vita','sce_sys_personal')
def graba(i,n,raros=()):   # raros: zonas de color escaso que deben tener sitio en la paleta
    p=os.path.join(S,n); os.makedirs(os.path.dirname(p),exist_ok=True); i=i.convert('RGB'); m=Image.new('RGB',(i.width,i.height*(1+len(raros)))); m.paste(i)
    for k,z in enumerate(raros): m.paste(i.crop(z).resize((i.width,i.height//2),Image.NEAREST),(0,i.height*(k+1)))
    q=i.quantize(palette=m.quantize(256,method=Image.Quantize.MEDIANCUT,kmeans=4),dither=Image.Dither.FLOYDSTEINBERG)
    v=q.getpalette()[:768]; q.putpalette(v+[0]*(768-len(v))); q.save(p,optimize=True,bits=8); c=Image.open(p); assert c.mode=='P' and len(c.getpalette())==768 and open(p,'rb').read()[24]==8; print(n,c.size,os.path.getsize(p))
icono,logo,escena=[Image.open(a).convert('RGB') for a in sys.argv[1:4]]; L=Image.LANCZOS
graba(icono.resize((128,128),L),'icon0.png'); graba(logo.resize((960,544),L),'pic0.png')
graba(escena.resize((882,500),L).crop((8,0,848,500)),'livearea/contents/bg.png',[(182,312,274,364),(756,378,776,402)])     # sin deformar; el conejo queda entero
graba(logo.crop((110,18,847,434)).resize((280,158),L),'livearea/contents/startup.png')   # logo en la puerta, por encima del boton Iniciar
