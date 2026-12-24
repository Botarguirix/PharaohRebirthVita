#include "img.h"
#include "plat.h"
#include <algorithm>
#include <atomic>
#include <deque>
#include <mutex>
#ifdef __vita__
#include <psp2/io/fcntl.h>
#include <psp2/kernel/threadmgr.h>
#endif
// ---- compresor DXT5 sencillo: extremos por los dos colores mas alejados en luz; no cuenta los pixeles transparentes
static inline int lum(const uint8_t* p){ return p[0]*2+p[1]*4+p[2]; }
static void bloque(const uint8_t* b,uint8_t* o){ int a0=0,a1=255; for(int i=0;i<16;i++){ int a=b[i*4+3]; a0=std::max(a0,a); a1=std::min(a1,a); } o[0]=(uint8_t)a0; o[1]=(uint8_t)a1; uint64_t m=0; if(a0>a1){ int d=a0-a1; for(int i=0;i<16;i++){ int k=((a0-b[i*4+3])*7+d/2)/d; uint64_t c=k==0?0:k==7?1:k+1; m|=c<<(3*i); } } for(int i=0;i<6;i++) o[2+i]=(uint8_t)(m>>(8*i));
    // eje principal de color, dos vueltas
    int n=0,s[3]={0,0,0},mn[3]={255,255,255},mx[3]={0,0,0}; for(int i=0;i<16;i++) if(b[i*4+3]){ n++; for(int c=0;c<3;c++){ int v=b[i*4+c]; s[c]+=v; mn[c]=std::min(mn[c],v); mx[c]=std::max(mx[c],v); } } uint16_t c0=0,c1=0; uint32_t idx=0;
    if(n){ float me[3]={s[0]/(float)n,s[1]/(float)n,s[2]/(float)n},ej[3]={(float)(mx[0]-mn[0]),(float)(mx[1]-mn[1]),(float)(mx[2]-mn[2])}; float co[6]={}; for(int i=0;i<16;i++) if(b[i*4+3]){ float r=b[i*4]-me[0],g=b[i*4+1]-me[1],z=b[i*4+2]-me[2]; co[0]+=r*r; co[1]+=r*g; co[2]+=r*z; co[3]+=g*g; co[4]+=g*z; co[5]+=z*z; }
        for(int v=0;v<3;v++){ float x=ej[0]*co[0]+ej[1]*co[1]+ej[2]*co[2],y=ej[0]*co[1]+ej[1]*co[3]+ej[2]*co[4],z=ej[0]*co[2]+ej[1]*co[4]+ej[2]*co[5]; float k=std::max(fabsf(x),std::max(fabsf(y),fabsf(z))); if(k<1e-3f) break; ej[0]=x/k; ej[1]=y/k; ej[2]=z/k; }
        float lo=1e9f,hi=-1e9f; int il=0,ih=0; for(int i=0;i<16;i++) if(b[i*4+3]){ float t=b[i*4]*ej[0]+b[i*4+1]*ej[1]+b[i*4+2]*ej[2]; if(t<lo){ lo=t; il=i; } if(t>hi){ hi=t; ih=i; } }
        auto q=[](const uint8_t* p){ return (uint16_t)(((p[0]*31+127)/255)<<11|((p[1]*63+127)/255)<<5|((p[2]*31+127)/255)); }; c0=q(b+ih*4); c1=q(b+il*4); if(c0<c1) std::swap(c0,c1);
        if(c0!=c1){ int P[4][3]; auto e=[](uint16_t c,int* r){ r[0]=(c>>11)*255/31; r[1]=(c>>5&63)*255/63; r[2]=(c&31)*255/31; }; e(c0,P[0]); e(c1,P[1]); for(int k=0;k<3;k++){ P[2][k]=(2*P[0][k]+P[1][k])/3; P[3][k]=(P[0][k]+2*P[1][k])/3; } for(int i=0;i<16;i++){ if(!b[i*4+3]) continue; int me2=1<<30,w=0; for(int k=0;k<4;k++){ int r=b[i*4]-P[k][0],g=b[i*4+1]-P[k][1],z=b[i*4+2]-P[k][2],d=r*r+g*g+z*z; if(d<me2){ me2=d; w=k; } } idx|=(uint32_t)w<<(2*i); } } }
    memcpy(o+8,&c0,2); memcpy(o+10,&c1,2); memcpy(o+12,&idx,4); }
static void comprime(const uint8_t* s,int w,int h,int paso,int tw,int th,Bytes& o){ o.resize((size_t)tw*th); uint8_t* d=o.data(); for(int y=0;y<th;y+=4) for(int x=0;x<tw;x+=4,d+=16){ uint8_t b[64]; for(int j=0;j<4;j++) for(int i=0;i<4;i++){ int X=std::min(x+i,w-1),Y=std::min(y+j,h-1); memcpy(b+(j*4+i)*4,s+(size_t)Y*paso+X*4,4); } bloque(b,d); } }
// ---- paquete en disco
struct Ind { uint32_t off,tam; }; static std::vector<Ind> ind; static uint32_t finA=0; static bool dxt=false,sucio=false; static plat::Cerrojo mu,muA; static std::string rPaq,rInd; static std::atomic<int> hechas{0},leidas{0}; static const uint32_t MARCA=0x32494250;
#ifdef __vita__
static SceUID ar=-1; static bool aLee(uint32_t o,void* d,uint32_t n){ std::lock_guard<plat::Cerrojo> q(muA); return sceIoPread(ar,d,n,o)==(int)n; } static bool aEsc(uint32_t o,const void* d,uint32_t n){ std::lock_guard<plat::Cerrojo> q(muA); return sceIoPwrite(ar,d,n,o)==(int)n; }
#else
static FILE* ar=nullptr; static bool aLee(uint32_t o,void* d,uint32_t n){ std::lock_guard<plat::Cerrojo> q(muA); return !fseek(ar,(long)o,SEEK_SET)&&fread(d,1,n,ar)==n; } static bool aEsc(uint32_t o,const void* d,uint32_t n){ std::lock_guard<plat::Cerrojo> q(muA); return !fseek(ar,(long)o,SEEK_SET)&&fwrite(d,1,n,ar)==n; }
#endif
struct Cab { uint32_t marca; int32_t img; uint16_t w,h,rx,ry,rw,rh,tw,th; uint32_t npx,nsil; uint8_t fmt,z[3]; };
void imgGuarda(){ if(!dxt||!sucio) return; std::lock_guard<plat::Cerrojo> q(mu); std::string t=rInd+".tmp"; FILE* f=fopen(t.c_str(),"wb"); if(!f) return; uint32_t c[4]={MARCA,(uint32_t)ind.size(),finA,0}; bool ok=fwrite(c,4,4,f)==4&&fwrite(ind.data(),8,ind.size(),f)==ind.size(); ok=!fclose(f)&&ok; if(ok){ remove(rInd.c_str()); rename(t.c_str(),rInd.c_str()); sucio=false; } }
static PiezaP fabrica(int img){ PiezaP p(new Pieza); Imagen im; if(!M.ccn.imagen(img,im)||!im.w||!im.h) return p; Pieza& t=*p; t.w=im.w; t.h=im.h; int x0=im.w,y0=im.h,x1=0,y1=0; Filas& f=t.sil; f.w=im.w; f.h=im.h; f.paso=(im.w+31)>>5; f.b.assign((size_t)f.paso*f.h,0);
    for(int y=0;y<im.h;y++){ const uint8_t* q=&im.px[(size_t)y*im.w*4+3]; uint32_t* b=&f.b[(size_t)y*f.paso]; for(int x=0;x<im.w;x++,q+=4) if(*q){ b[x>>5]|=1u<<(x&31); if(x<x0) x0=x; if(x>=x1) x1=x+1; if(y<y0) y0=y; y1=y+1; } }
    if(x1<=x0) return p; t.rx=x0; t.ry=y0; t.rw=x1-x0; t.rh=y1-y0; if(dxt){ t.fmt=1; t.tw=(t.rw+3)&~3; t.th=(t.rh+3)&~3; comprime(&im.px[((size_t)y0*im.w+x0)*4],t.rw,t.rh,im.w*4,t.tw,t.th,t.px); } else { t.fmt=2; t.tw=t.rw; t.th=t.rh; t.px.resize((size_t)t.rw*t.rh*4); for(int y=0;y<t.rh;y++) memcpy(&t.px[(size_t)y*t.rw*4],&im.px[((size_t)(y+y0)*im.w+x0)*4],(size_t)t.rw*4); } hechas++; return p; }
static PiezaP leePaq(int img,bool soloSil){ Ind i; { std::lock_guard<plat::Cerrojo> q(mu); if((size_t)img>=ind.size()||!ind[img].tam) return nullptr; i=ind[img]; } Cab c; PiezaP p(new Pieza); Pieza& t=*p; Bytes b; if(soloSil){ if(!aLee(i.off,&c,sizeof c)) return nullptr; } else { b.resize(i.tam); if(!aLee(i.off,b.data(),i.tam)) return nullptr; memcpy(&c,b.data(),sizeof c); }
    if(c.marca!=MARCA||c.img!=img||sizeof(Cab)+c.npx+c.nsil!=i.tam) return nullptr; t.w=c.w; t.h=c.h; t.rx=c.rx; t.ry=c.ry; t.rw=c.rw; t.rh=c.rh; t.tw=c.tw; t.th=c.th; t.fmt=c.fmt; t.sil.w=c.w; t.sil.h=c.h; t.sil.paso=(c.w+31)>>5; t.sil.b.resize(c.nsil/4); if(soloSil){ if(c.nsil&&!aLee(i.off+(uint32_t)sizeof c+c.npx,t.sil.b.data(),c.nsil)) return nullptr; } else { if(c.nsil) memcpy(t.sil.b.data(),&b[sizeof c+c.npx],c.nsil); memmove(b.data(),b.data()+sizeof c,c.npx); b.resize(c.npx); t.px.swap(b); } leidas++; return p; }
static void escribe(int img,const Pieza& t){ Cab c{}; c.marca=MARCA; c.img=img; c.w=(uint16_t)t.w; c.h=(uint16_t)t.h; c.rx=(uint16_t)t.rx; c.ry=(uint16_t)t.ry; c.rw=(uint16_t)t.rw; c.rh=(uint16_t)t.rh; c.tw=(uint16_t)t.tw; c.th=(uint16_t)t.th; c.fmt=t.fmt; c.npx=(uint32_t)t.px.size(); c.nsil=(uint32_t)t.sil.b.size()*4; uint32_t n=(uint32_t)sizeof c+c.npx+c.nsil,o; Bytes b(n); memcpy(b.data(),&c,sizeof c); if(c.npx) memcpy(&b[sizeof c],t.px.data(),c.npx); if(c.nsil) memcpy(&b[sizeof c+c.npx],t.sil.b.data(),c.nsil);
    { std::lock_guard<plat::Cerrojo> q(mu); if((size_t)img>=ind.size()||ind[img].tam) return; o=finA; finA+=n; } if(!aEsc(o,b.data(),n)){ static int av=0; if(av++<3) plat::registro("[cache] no puedo escribir (sin espacio?)\n"); return; } std::lock_guard<plat::Cerrojo> q(mu); ind[img]={o,n}; sucio=true; }
PiezaP imgPieza(int img){ if(dxt) if(PiezaP p=leePaq(img,false)) return p; PiezaP p=fabrica(img); if(dxt) escribe(img,*p); return p; }
const Filas& imgSilueta(int img){ static std::vector<Filas*> C; static const Filas nada; if(img<0) return nada; if((size_t)img<C.size()&&C[img]) return *C[img]; if((size_t)img>=C.size()) C.resize(std::max<size_t>(img+1,M.ccn.nImagenes())); PiezaP p; if(dxt) p=leePaq(img,true); if(!p) p=imgPieza(img); Filas* f=new Filas(std::move(p->sil)); f->llena=f->w>0&&f->h>0; for(int y=0;y<f->h&&f->llena;y++) for(int x=0;x<f->w;x+=32){ const uint32_t m=f->w-x>=32?~0u:(1u<<(f->w-x))-1; if((f->b[(size_t)y*f->paso+(x>>5)]&m)!=m){ f->llena=false; break; } } return *(C[img]=f); }   // la piden todos los choques: acceso directo
// ---- carga adelantada en otros nucleos
static std::deque<int> pedidas; static std::deque<std::pair<int,PiezaP>> listas; static size_t enCola=0; static int activas=0;
// Sin nada pedido, los nucleos 1 a 3 preparan de fondo las imagenes que falten de todo el juego (solo la primera vez)
static std::atomic<bool> permiso{true}; void imgFondo(bool p){ permiso=p; }   // el juego lo quita cuando va justo
static bool deFondo(){ static size_t sig=0; static int hechasF=0; if(!dxt||!permiso) return false; int i=-1; bool fin=false; { std::lock_guard<plat::Cerrojo> q(mu); while(sig<ind.size()&&ind[sig].tam) sig++; if(sig<ind.size()) i=(int)sig++; else if(hechasF){ hechasF=0; fin=true; } if(i>=0&&++hechasF%1000==0) fin=true; }
    if(i>=0){ PiezaP p=fabrica(i); hechas--; escribe(i,*p); } if(fin){ imgGuarda(); plat::registro(i>=0?"[cache] de fondo: voy por la imagen %d de %d\n":"[cache] de fondo: terminado (%d, %d)\n",i,(int)ind.size()); } return i>=0; }
template<int N> static void obrero(){ for(;;){ int i=-1; { std::lock_guard<plat::Cerrojo> q(mu); if(!pedidas.empty()&&enCola<(8u<<20)){ i=pedidas.front(); pedidas.pop_front(); activas++; } } if(i<0){ if(!N||!deFondo()) plat::duerme(4); continue; } PiezaP p=imgPieza(i); std::lock_guard<plat::Cerrojo> q(mu); activas--; enCola+=p->px.size(); listas.push_back({i,p}); } }
void imgPide(const std::vector<int>& L){ static bool ya=false; if(!ya){ ya=true; plat::hilo(obrero<1>,1); plat::hilo(obrero<2>,2); plat::hilo(obrero<0>,0); plat::hilo(obrero<3>,3); /* el 3 solo con CapUnlocker */ } std::lock_guard<plat::Cerrojo> q(mu); pedidas.assign(L.begin(),L.end()); }
bool imgLista(int& img,PiezaP& p){ std::lock_guard<plat::Cerrojo> q(mu); if(listas.empty()) return false; img=listas.front().first; p=listas.front().second; enCola-=p->px.size(); listas.pop_front(); return true; }
int imgFaltan(){ std::lock_guard<plat::Cerrojo> q(mu); return (int)(pedidas.size()+listas.size())+activas; }
int imgNuevas(const std::vector<int>& L){ if(!dxt) return 0; std::lock_guard<plat::Cerrojo> q(mu); int n=0; for(int i:L) if((size_t)i<ind.size()&&!ind[i].tam) n++; return n; }
void imgAbre(bool d){ dxt=d; if(!d) return; ind.assign(M.ccn.nImagenes(),{0,0}); rPaq=plat::partida("../cache/imagenes.bin"); rInd=plat::partida("../cache/imagenes.idx"); finA=16; bool bien=false; if(FILE* f=fopen(rInd.c_str(),"rb")){ uint32_t c[4]; if(fread(c,4,4,f)==4&&c[0]==MARCA&&c[1]==ind.size()&&fread(ind.data(),8,ind.size(),f)==ind.size()){ finA=c[2]; bien=true; } else ind.assign(ind.size(),{0,0}); fclose(f); }
#ifdef __vita__
    ar=sceIoOpen(rPaq.c_str(),SCE_O_RDWR|SCE_O_CREAT|(bien?0:SCE_O_TRUNC),0666); if(ar<0){ plat::registro("[cache] no puedo abrir %s\n",rPaq.c_str()); dxt=false; }
#else
    ar=bien?fopen(rPaq.c_str(),"r+b"):nullptr; if(!ar){ ar=fopen(rPaq.c_str(),"w+b"); ind.assign(ind.size(),{0,0}); finA=16; } if(!ar) dxt=false;
#endif
    int n=0; for(auto& i:ind) n+=i.tam!=0; plat::registro("[cache] %d de %d imagenes preparadas, %.1f MiB\n",n,(int)ind.size(),finA/1048576.); }
std::string imgCrudo(){ char b[120]; snprintf(b,120,"imagenes: %d pedidas, %d listas, %d en marcha, %u KB en cola",(int)pedidas.size(),(int)listas.size(),activas,(unsigned)(enCola>>10)); return b; }   // sin candado, para el vigilante
std::string imgEstado(){ char b[100]; snprintf(b,100,"%d preparadas, %d leidas, faltan %d",hechas.exchange(0),leidas.exchange(0),imgFaltan()); return b; }
