"""Lector de datos de Multimedia Fusion 2 (build 284 Unicode) desde el .exe original. Solo analisis: su salida va a work/ (nunca a la Vita)."""
import struct,zlib
def u16(b,o): return struct.unpack_from('<H',b,o)[0]
def s16(b,o): return struct.unpack_from('<h',b,o)[0]
def u32(b,o): return struct.unpack_from('<I',b,o)[0]
def s32(b,o): return struct.unpack_from('<i',b,o)[0]
def rot(v): return ((v<<7)+(v>>1))&255
def tabla(k,m=0):
    k=bytearray(k)+bytes(300); k=k[:256]; n=k.index(0); last=v=m
    for i in range(n+1): v=rot(v); k[i]^=v; last=(last+k[i]*((v&1)+2))&255
    k[n+1]=last; T=list(range(256)); h=m; j=p=0
    for i in range(256):
        h=rot(h)
        if h==k[p]: h=rot(m); p=0
        j=(j+(h^k[p])+T[i])&255; T[i],T[j]=T[j],T[i]; p+=1
    return T
def rc4(T,d):
    T=T[:]; i=j=0; o=bytearray(d)
    for x in range(len(o)):
        i=(i+1)&255; j=(j+T[i])&255; T[i],T[j]=T[j],T[i]; o[x]^=T[(T[i]+T[j])&255]
    return bytes(o)
def wstr(d,o=0):
    e=o
    while e+1<len(d) and u16(d,e): e+=2
    return d[o:e].decode('utf-16le','replace')
class CCN:
    def __init__(s,path):
        s.b=open(path,'rb').read(); i=s.b.index(b'PAMU\x02\x03'); s.T=None
        s.raw=s.lista(i+16,len(s.b)); s.c={}
        for t,f,o,l in s.raw: s.c.setdefault(t,(t,f,o,l))
        g=lambda t: wstr(s.leer(s.c[t])) if t in s.c else ''
        s.nombre=g(0x2224); k=g(0x222e)+s.nombre
        s.T=tabla(bytes(x for x in k.encode('utf-16le') if x))
        s.frames=[s.frame(o,l) for t,f,o,l in s.raw if t==0x3333]
        s.objetos=s.objs()
        s.exts=s.extlist()
    def lista(s,q,end):
        L=[]
        while q+8<=end:
            t,f,l=struct.unpack_from('<HHI',s.b,q); L.append((t,f,q+8,l)); q+=8+l
            if t==0x7f7f: break
        return L
    def leer(s,c):
        t,f,o,l=c; d=s.b[o:o+l]
        if f==1: return zlib.decompress(d[8:8+u32(d,4)])
        if f==3: r=rc4(s.T,d[4:]); return zlib.decompress(r[4:4+u32(r,0)])
        if f==2: return rc4(s.T,d)
        return d
    def frame(s,o,l):
        c={x[0]:x for x in s.lista(o,o+l)}
        return {'nombre':wstr(s.leer(c[0x3335])),'c':c}
    def objs(s):
        t,f,o,l=s.c[0x2229]; n=u32(s.b,o); q=o+4; R={}
        for _ in range(n):
            L=s.lista(q,o+l); q=L[-1][2]+L[-1][3]; D={x[0]:s.leer(x) for x in L}
            h=D[0x4444]; R[u16(h,0)]={'tipo':s16(h,2),'flags':u16(h,4),'ink':u32(h,8),'inkp':u32(h,12),'nombre':wstr(D.get(0x4445,b'')),'prop':D.get(0x4446,b''),'fx':D.get(0x4448)}
        return R
    def extlist(s):
        d=s.leer(s.c[0x2234]); n=u16(d,0); q=4; R={}
        for _ in range(n):
            z=abs(s16(d,q)); R[u16(d,q+2)]=wstr(d,q+16); q+=z
        return R
    def eventos(s,fr):
        d=s.leer(fr['c'][0x333d]); q=0; G=[]; H={}
        while q<len(d):
            tag=d[q:q+4]; q+=4
            if tag==b'ER>>':
                H['cab']=struct.unpack_from('<3H',d,q); q+=6+34; nq=u16(d,q); q+=2
                H['cual']=[struct.unpack_from('<Hh',d,q+4*i) for i in range(nq)]; q+=4*nq
            elif tag==b'ERes': H['res']=u32(d,q); q+=4
            elif tag==b'ERev':
                e=q+4+u32(d,q); q+=4
                while q<e: z=abs(s16(d,q)); G.append(s.grupo(d,q)); q+=z
            elif tag==b'<<ER': break
            else: raise ValueError((tag,q))
        return H,G
    def grupo(s,d,q):
        z,nc,na,fl=struct.unpack_from('<hBBH',d,q); fin=q-z; G={'flags':fl,'linea':u16(d,q+6),'r':(u32(d,q+8),u32(d,q+12)),'c':[],'a':[]}; q+=16
        for i in range(nc+na):
            sz,t,n,oi,oil,f1,f2,np,dt=struct.unpack_from('<HhhHhBBBB',d,q); p=q+14+(2 if i<nc else 0); P=[]
            for _ in range(np):
                ps,pc=struct.unpack_from('<Hh',d,p); P.append((pc,d[p+4:p+ps])); p+=ps
            G['c' if i<nc else 'a'].append({'t':t,'n':n,'oi':oi,'oil':oil,'f':f1,'f2':f2,'dt':dt,'p':P}); q+=sz
        assert q==fin,(q,fin,z,nc,na); return G
def tokens(x):
    """x = datos de un parametro de expresion tras el codigo de comparacion"""
    q=0; R=[]
    while q+4<=len(x):
        t,n=struct.unpack_from('<hh',x,q)
        if t==0 and n==0: break
        sz=u16(x,q+4); R.append((t,n,x[q+6:q+sz])); q+=max(sz,6)
    return R
EXPR={22,23,45,46,15,27,59,62,28,53,54}
