# Dibuja el icono y la LiveArea propios (nada sacado del juego). PNG de 8 bits con paleta completa y sin transparencia.
from PIL import Image,ImageDraw,ImageFont
import os,math
R=os.path.join(os.path.dirname(__file__),'..','vita'); S=os.path.join(R,'sce_sys'); F=lambda n,t:ImageFont.truetype(os.path.join(R,'fuentes',n+'.ttf'),t)
def cielo(w,h):
    m=Image.new('RGB',(w,h)); d=ImageDraw.Draw(m)
    for y in range(h):
        k=y/h; d.line([(0,y),(w,y)],fill=(int(40+190*k),int(18+95*k),int(60-10*k)))
    return m
def paisaje(w,h,sol,pir,suelo):
    m=cielo(w,h); d=ImageDraw.Draw(m); x,y,r=sol; d.ellipse([x-r,y-r,x+r,y+r],fill=(255,206,96))
    for cx,a in pir:
        alto=a*.62; d.polygon([(cx,suelo-alto),(cx-a/2,suelo),(cx+a*.12,suelo)],fill=(196,128,52)); d.polygon([(cx,suelo-alto),(cx+a*.12,suelo),(cx+a/2,suelo)],fill=(112,62,34))
        for i in range(1,7): q=i/7; d.line([(cx-a/2*q,suelo-alto*(1-q)),(cx+a*.12*q,suelo-alto*(1-q))],fill=(166,102,42),width=max(1,w//480))
    d.rectangle([0,suelo,w,h],fill=(74,38,28)); return m
def ojo(m,cx,cy,e,c=(255,214,110)):
    d=ImageDraw.Draw(m); g=max(2,int(e*.09)); d.arc([cx-e,cy-e*.62,cx+e,cy+e*.62],190,350,fill=c,width=g); d.arc([cx-e,cy-e*.55,cx+e,cy+e*.5],20,160,fill=c,width=g); d.ellipse([cx-e*.26,cy-e*.3,cx+e*.26,cy+e*.22],fill=c); d.arc([cx-e*1.1,cy-e*1.05,cx+e*1.1,cy+e*.5],205,335,fill=c,width=g); d.line([(cx-e*.1,cy+e*.45),(cx-e*.1,cy+e)],fill=c,width=g); d.line([(cx+e*.15,cy+e*.45),(cx+e*.7,cy+e*.95)],fill=c,width=g)
def letrero(m,t,x,y,f,c=(255,226,150)):
    d=ImageDraw.Draw(m)
    for a in (-3,0,3):
        for b in (-3,0,3): d.text((x+a,y+b),t,font=f,fill=(48,20,20),anchor='mm')
    d.text((x,y),t,font=f,fill=c,anchor='mm')
def graba(m,n):
    p=os.path.join(S,n); os.makedirs(os.path.dirname(p),exist_ok=True); q=m.convert('RGB').quantize(256,method=Image.Quantize.MEDIANCUT,dither=Image.Dither.FLOYDSTEINBERG); a=q.getpalette()[:768]; q.putpalette(a+[0]*(768-len(a))); q.save(p,optimize=True); z=Image.open(p); assert z.mode=='P' and len(z.getpalette())==768 and 'transparency' not in z.info,p
i=paisaje(512,512,(256,190,150),[(256,440)],430); ojo(i,256,330,62); graba(i.resize((128,128),Image.LANCZOS),'icon0.png')
p=paisaje(960,544,(690,190,120),[(700,430),(450,220),(900,200)],440); letrero(p,'PHARAOH',300,150,F('Audiowide',84)); letrero(p,'REBIRTH+',300,240,F('Audiowide',84)); letrero(p,'PS Vita',300,320,F('Audiowide',34)); graba(p,'pic0.png')
b=paisaje(840,500,(640,120,80),[(420,520),(130,220),(730,240)],430); letrero(b,'PHARAOH REBIRTH+',420,56,F('Audiowide',50)); graba(b,'livearea/contents/bg.png')
s=paisaje(280,158,(140,60,42),[(140,170)],132); ojo(s,140,98,20); graba(s,'livearea/contents/startup.png')
open(os.path.join(S,'livearea/contents/template.xml'),'w',newline='\n').write('<?xml version="1.0" encoding="utf-8"?>\n<livearea style="a1" format-ver="01.00" content-rev="1">\n  <livearea-background>\n    <image>bg.png</image>\n  </livearea-background>\n  <gate>\n    <startup-image>startup.png</startup-image>\n  </gate>\n</livearea>\n')
