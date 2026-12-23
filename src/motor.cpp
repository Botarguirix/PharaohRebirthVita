#include "motor.h"
#include "plat.h"
#include "img.h"
#include <algorithm>
Motor M; const U16 vacio;
static const float PI=3.14159265358979f;
int Motor::azar(int n){ semilla=(uint16_t)(semilla*0x7ab7+1); return (int)(((uint32_t)semilla*(uint32_t)(n&0xffff))>>16); }
int Motor::dirAzar(uint32_t m){ if(!m||m==0xffffffffu){ semilla=(uint16_t)(semilla*0x7ab7+1); return semilla>>11; }
    int n=0,u=0; for(int i=0;i<32;i++) if(m>>i&1){ n++; u=i; } if(n==1) return u; int k=azar(n); for(int i=0;i<32;i++) if((m>>i&1)&&--k<0) return i; return 0; }
// ---- orden de dibujo
void Motor::zQuita(Obj* o){ CapaV& c=capas[o->capa]; if(o->zAtras) o->zAtras->zDel=o->zDel; else if(c.atras==o) c.atras=o->zDel; if(o->zDel) o->zDel->zAtras=o->zAtras; else if(c.del==o) c.del=o->zAtras; o->zAtras=o->zDel=nullptr; }
void Motor::zPon(Obj* o,bool delante){ CapaV& c=capas[o->capa]; o->zAtras=o->zDel=nullptr; if(!c.atras){ c.atras=c.del=o; return; } if(delante){ o->zAtras=c.del; c.del->zDel=o; c.del=o; } else { o->zDel=c.atras; c.atras->zAtras=o; c.atras=o; } }
void Motor::zDetras(Obj* o,Obj* de){ if(o==de||o->capa!=de->capa) return; Obj* p=o->zAtras; while(p&&p!=de) p=p->zAtras; if(!p) return; zQuita(o); CapaV& c=capas[o->capa]; o->zDel=de; o->zAtras=de->zAtras; if(de->zAtras) de->zAtras->zDel=o; else c.atras=o; de->zAtras=o; }
void Motor::zDelante(Obj* o,Obj* de){ if(o==de||o->capa!=de->capa) return; Obj* p=o->zDel; while(p&&p!=de) p=p->zDel; if(!p) return; zQuita(o); CapaV& c=capas[o->capa]; o->zAtras=de; o->zDel=de->zDel; if(de->zDel) de->zDel->zAtras=o; else c.del=o; de->zDel=o; }
void Motor::capaDe(Obj* o,int c){ if(c<0||c>=(int)capas.size()||c==o->capa) return; bool z=o->inf->oe&0x200; if(z) zQuita(o); o->capa=c; if(z) zPon(o,true); }
// ---- medidas
static void gira(const Obj* o,float dx,float dy,float& rx,float& ry){ if(o->ang==0){ rx=dx; ry=dy; return; } float a=o->ang*PI/180,c=cosf(a),s=sinf(a); if(o->ang==90) c=0,s=1; else if(o->ang==180) c=-1,s=0; else if(o->ang==270) c=0,s=-1; rx=dx*c+dy*s; ry=-dx*s+dy*c; }
void Motor::mide(Obj* o){ const Medida& m=ccn.medida(o->img); if(o->ang==0&&o->ex==1&&o->ey==1){ if(o->w==m.w&&o->h==m.h&&o->hx==m.hx&&o->hy==m.hy) return; o->li->cajasV=false; o->w=m.w; o->h=m.h; o->hx=m.hx; o->hy=m.hy; return; }
    o->li->cajasV=false; int w=(int)(m.w*fabsf(o->ex)),h=(int)(m.h*fabsf(o->ey)),hx=(int)(m.hx*o->ex),hy=(int)(m.hy*o->ey); if(o->ang==0){ o->w=w; o->h=h; o->hx=hx; o->hy=hy; return; }
    float x0=1e9f,y0=1e9f,x1=-1e9f,y1=-1e9f; for(int i=0;i<4;i++){ float rx,ry; gira(o,(float)((i&1?w:0)-hx),(float)((i&2?h:0)-hy),rx,ry); x0=std::min(x0,rx); x1=std::max(x1,rx); y0=std::min(y0,ry); y1=std::max(y1,ry); }
    o->hx=(int)floorf(-x0+.5f); o->hy=(int)floorf(-y0+.5f); o->w=(int)floorf(x1-x0+.5f); o->h=(int)floorf(y1-y0+.5f); }
void Motor::puntoAccion(const Obj* o,int& x,int& y){ x=o->x; y=o->y; if(o->tipo!=2||o->img<=0) return; const Medida& m=ccn.medida(o->img); float rx,ry; gira(o,(m.ax-m.hx)*o->ex,(m.ay-m.hy)*o->ey,rx,ry); x+=(int)rx; y+=(int)ry; }
void Motor::pon(Obj* o,int x,int y){ if(o->x!=x||o->y!=y){ o->x=x; o->y=y; o->cambio=true; o->li->cajasV=false; } }
// ---- animacion (mismo orden de pasos que el original)
void Motor::anima(Obj* o,bool avanza){ if(o->inf->anim.empty()) return; int an=o->fAn?o->fAn-1:0; bool gira360=false;
    if(an!=o->an){ o->an=an; int k=std::min(an,(int)o->inf->anim.size()-1); Anim* a=o->inf->anim[o->inf->animDe[k]]; if(a!=o->pa){ o->pa=a; o->dirA=-1; o->cua=0; } }
    int d=o->fDir?o->fDir-1:o->dir; if(!o->pa) return; bool rot=(o->inf->flags2&0x40)&&(o->pa->tiene&1);
    if(d!=o->dirA){ o->dirA=d; int r=d; if(!(o->pa->tiene>>d&1)){ uint8_t t=o->pa->tri[d],a=o->pa->anti[d]; r=(a&0x40)||(!(t&0x40)&&o->dirPrev>=0&&((d-o->dirPrev)&31)<16)?a&63:t&63; } else o->dirPrev=d;
        if(rot){ r=0; gira360=true; o->ang=(float)(d*360/32.0); o->pd=nullptr; }
        AnimDir* p=&o->pa->dir[r]; if(p!=o->pd){ o->pd=p; o->rep=p->repite; o->vuelta=p->vuelta; if(p->minV!=o->vmin||p->maxV!=o->vmax){ o->vmin=o->vel=p->minV; o->vmax=p->maxV; o->vdif=o->vmax-o->vmin; o->velC=-1; }
            o->ncua=(int)p->img.size(); if(o->fCua&&o->ncua<=o->fCua-1) o->fCua=0; if(o->ncua<=o->cua) o->cua=0; if(!o->parada&&o->ncua){ o->img=p->img[o->cua]; mide(o); o->cambio=true; }
            if(o->ncua==1){ if(!o->vmin) o->ncua=0; mide(o); return; } } }
    if((!avanza&&!o->fCua)||(!gira360&&!o->ncua)||!o->pd) return;
    int v=o->fVel?o->fVel-1:0; if(v!=o->velC){ o->velC=v; if(!o->vdif) o->vel=o->fVel?o->fVel-1:o->vmin; else o->vel=o->fVel?std::min(o->vmax,o->vdif*v/100+o->vmin):o->vdif/2+o->vmin; }
    int c; if(o->fCua>0) c=o->fCua-1; else { if(!o->vel||o->parada) return; c=o->cua; int k=o->cont+o->vel; while(k>100){ c++; k-=100; if(c<o->ncua) continue; c=o->vuelta; if(o->rep&&--o->rep==0){
                o->ncua=0; if(o->fAn){ o->fAn=0; o->fDir=0; o->fVel=0; } if(gira360){ mide(o); o->cambio=true; } evDispara(o->li->finAnim,o,o->an,nullptr); return; } }
        o->cont=k; }
    if(c<0||c>=(int)o->pd->img.size()) c=0; o->cua=c; o->img=o->pd->img[c]; mide(o); o->cambio=true; }
void Motor::dirige(Obj* o,int d){ d&=31; if(o->dir==d) return; o->dir=d; if(o->tipo==2) anima(o,false); }
// ---- vida de los objetos
Obj* Motor::crea(int oi,const Inst* in,int x,int y,int dir,int capa,bool ini){ if(oi<0||oi>=(int)ccn.oi.size()||!ccn.oi[oi]) return nullptr; InfoObj* f=ccn.oi[oi]; if(nObj>=4000||f->tipo<2) return nullptr;
    auto it=deOi.find(oi); if(it==deOi.end()) return nullptr; Obj* o; if(libres.empty()) o=new Obj; else { o=libres.back(); libres.pop_back(); auto s=std::move(o->str); auto a=std::move(o->chAhora),b=std::move(o->chAntes); *o=Obj(); s.clear(); a.clear(); b.clear(); o->str=std::move(s); o->chAhora=std::move(a); o->chAntes=std::move(b); }
    size_t k=0; while(k<hueco.size()&&hueco[k]) k++; if(k==hueco.size()) hueco.push_back(nullptr); hueco[k]=o; nObj++; o->num=(int)k; o->id=++cid; o->oi=oi; o->tipo=f->tipo; o->inf=f;
    if(in){ if(x==INT32_MIN) x=in->x; if(y==INT32_MIN) y=in->y; if(capa<0) capa=in->capa; } if(capa<0) capa=0; if(capa>=(int)capas.size()) capa=(int)capas.size()-1; o->x=x; o->y=y; o->capa=capa;
    Lista* l=listas[it->second]; o->li=l; o->sig=l->prim; if(l->prim) l->prim->ant=o; l->prim=o; l->cajasV=false; if(!l->n++) for(int q:l->enCual) cuales[q].viejo=true;
    o->vis=f->flags2&8; uint32_t t=f->tinta&0xfff; o->tinta=t==0xd?0:t; if(f->tinta&0x1000){ o->conFiltro=true; o->filtro=f->tintaP; } else if(t==1){ o->conFiltro=true; int a=(int)(f->tintaP&255); o->filtro=0xffffff|(uint32_t)(a>=128?0:255-2*a)<<24; o->tinta=0; }
    if(t==0xd){ o->fxn=0; if(f->fx.size()>=4){ o->fxn=rS32(&f->fx[0])+1; for(int i=0;i<2&&12+4*i<=(int)f->fx.size();i++) o->fxp[i]=rF32(&f->fx[8+4*i]); } }
    if(f->oe&0x100){ for(size_t i=0;i<f->val.size()&&i<NVAL;i++) o->val[i]=Num(f->val[i]); o->fl=f->valFlags; o->str=f->str; }
    o->dir=dir>=0?dir&31:f->dirIni?dirAzar(f->dirIni):0;   // sin direcciones marcadas empieza en 0
    if(o->tipo==2){ if(f->anim.size()>3&&f->anim[3]) o->fAn=4; anima(o,false); }
    else if(o->tipo==3||o->tipo==7){ int s=rU16(&f->prop[36]); if(s&&(size_t)s+14<=f->prop.size()){ const uint8_t* p=&f->prop[s]; o->tw=o->w=rS32(p+4); o->th=o->h=rS32(p+8); if(o->tipo==3&&rS32(p+12)>0){ const uint8_t* q=p+rS32(p+16); o->fuente=rU16(q); o->color=rU32(q+4)&0xffffff; o->txt=cad16(q+8,f->prop.data()+f->prop.size()-q-8); o->parr=0; } } }
    else if(o->tipo>=32) extCrea(o);
    if(f->oe&0x200) zPon(o,true); return o; }
void Motor::destruye(Obj* o){ if(o->destr) return; o->destr=true; if(o->tipo==2&&o->inf->anim.size()>4&&o->inf->anim[4]&&!o->muere){ o->muere=true; o->fAn=5; anima(o,false); if(!o->rep) o->rep=1; return; } matar.push_back(o); }
void Motor::quita(Obj* o){ Lista* l=o->li; if(o->ant) o->ant->sig=o->sig; else l->prim=o->sig; if(o->sig) o->sig->ant=o->ant; l->cajasV=false; if(!--l->n) for(int q:l->enCual) cuales[q].viejo=true; if(o->inf->oe&0x200) zQuita(o); dibSuelta(o); delete o->ext; o->ext=nullptr; hueco[o->num]=nullptr; nObj--; libres.push_back(o); }
void Motor::trasMover(Obj* o){ o->cambio=false; if(o->destr) return;
    if(!o->li->choqueFondo.empty()&&chocaFondo(o,true)) evDispara(o->li->choqueFondo,o,0,nullptr);
    if(o->li->choca&&!o->duerme){ static std::vector<Obj*> v; v.clear(); for(Obj* b:hueco) if(b&&b!=o&&b->tipo==2&&!b->destr&&!b->duerme&&b->capa==o->capa&&b->li->choca&&choca(o,b)) v.push_back(b);
        std::vector<Obj*> w=v; for(Obj* b:w) if(!b->destr){ Obj *p=b,*q=o; if(b->tipo<o->tipo){ p=o; q=b; } evDispara(q->li->choque,q,p->oi,p); } } }
void Motor::manejaObj(Obj* o){ if(o->muere){ anima(o,true); if(o->fAn!=5) matar.push_back(o),o->muere=false; return; } if(o->destr) return;
    int x=o->izq(),y=o->arr();
    if(o->duerme){ if(z[0]<=o->w+x&&x<=z[2]&&z[1]<=o->h+y&&y<=z[3]) o->duerme=false; return; }
    if(o->flash){ o->flashC-=dtms; if(o->flashC<=0){ o->flashC+=o->flash; o->vis=!o->vis; } }
    if(o->tipo!=2) return; anima(o,true); if(o->cambio) trasMover(o);
    // Como el original: si no es de sueno "manual", no se duerme nada que participe en choques o en entrar y salir del nivel
    const uint32_t oe=o->inf->oe; if(!(oe&0x8000?oe&0x4000:(o->li->lim&0x500)||((o->li->lim&0x200)&&(cu.flags&0x20)))){ x=o->izq(); y=o->arr(); if(o->w+x<z[0]||z[2]<x||o->h+y<z[1]||z[3]<y){ if(z[4]<=o->w+x&&x<=z[6]&&z[5]<=o->h+y&&y<=z[7]) o->duerme=true; else if(!(o->inf->oe&0x2000)){ if(!o->destr){ o->destr=true; matar.push_back(o); } } } } }
// ---- pantalla y capas
void Motor::centra(int x,int y,int que){ int nx=pend?psx:sx,ny=pend?psy:sy; if(que&1) nx=std::max(0,std::min(x-ventW/2,cu.w-ventW)); if(que&2) ny=std::max(0,std::min(y-ventH/2,cu.h-ventH)); psx=nx; psy=ny; pend=true; }
void Motor::aplicaScroll(){ int nx=pend?psx:sx,ny=pend?psy:sy; pend=false; int dx=nx-sx,dy=ny-sy; if(!dx&&!dy) return;
    for(Obj* o:hueco) if(o&&(o->inf->oe&0x200)){ if(o->inf->oe&0x800){ o->x+=dx; o->y+=dy; o->li->cajasV=false; } else { CapaV& c=capas[o->capa]; int ax=sx,bx=nx,ay=sy,by=ny; if(c.flags&1){ ax=(int)((float)sx*c.cx); bx=(int)((float)nx*c.cx); } if(c.flags&2){ ay=(int)((float)sy*c.cy); by=(int)((float)ny*c.cy); } if(int mx=dx-(bx-ax)){ o->x+=mx; o->li->cajasV=false; } if(int my=dy-(by-ay)){ o->y+=my; o->li->cajasV=false; } } }
    sx=nx; sy=ny; z[0]=nx-64<0?z[4]:nx-64; z[1]=ny-16<0?z[5]:ny-16; z[2]=nx+ventW+64>cu.w?z[6]:nx+ventW+64; z[3]=ny+ventH+16>cu.h?z[7]:ny+ventH+16; }
// ---- choques
uint32_t Filas::trozo(int x,int y) const { const uint32_t* f=&b[(size_t)y*paso]; int k=x>>5,r=x&31; auto g=[&](int i)->uint32_t{ return i>=0&&i<paso?f[i]:0; }; return r?g(k)>>r|g(k+1)<<(32-r):g(k); }
const Filas& Motor::silueta(int img){ return imgSilueta(img); }
struct Malla { const Filas* f; bool llana,caja; float ia,ib,ic,id; int x,y; const Obj* o; int hx,hy; };
static Malla malla(const Obj* o){ Malla m; m.o=o; m.caja=o->inf->flags2&4; m.f=m.caja?nullptr:&M.silueta(o->img); m.x=o->izq(); m.y=o->arr(); m.llana=o->ang==0&&o->ex==1&&o->ey==1; if(!m.llana&&!m.caja){ const Medida& k=M.ccn.medida(o->img); m.hx=k.hx; m.hy=k.hy; float a=o->ang*PI/180,c=cosf(a),s=sinf(a); float x=o->ex?1/o->ex:0,y=o->ey?1/o->ey:0; m.ia=c*x; m.ib=-s*x; m.ic=s*y; m.id=c*y; } return m; }
static inline bool enMalla(const Malla& m,int x,int y){ if(m.caja) return true; if(m.llana) return m.f->en(x-m.x,y-m.y); float dx=x+.5f-m.o->x,dy=y+.5f-m.o->y; return m.f->en((int)floorf(dx*m.ia+dy*m.ib+m.hx),(int)floorf(dx*m.ic+dy*m.id+m.hy)); }
// Palabras de 32 pixeles de una silueta, bajando fila a fila (x,y dentro de ella)
struct Tira { const uint32_t* p; int paso,r; bool dos; Tira(const Malla& m,int x,int y){ if(m.caja){ static const uint32_t U=~0u; p=&U; paso=0; r=0; dos=false; return; } int k=x-m.x; paso=m.f->paso; r=k&31; p=&m.f->b[(size_t)(y-m.y)*paso+(k>>5)]; dos=r&&(k>>5)+1<paso; } inline uint32_t lee(){ uint32_t v=p[0]>>r; if(dos) v|=p[1]<<(32-r); p+=paso; return v; } };
static bool cruzan(const Malla& a,const Malla& b,int x0,int y0,int x1,int y1){ if(x0>=x1||y0>=y1) return false; if(a.caja&&b.caja) return true;
    if((a.llana||a.caja)&&(b.llana||b.caja)){ for(int x=x0;x<x1;x+=32){ const uint32_t m=x1-x>=32?~0u:(1u<<(x1-x))-1; Tira p(a,x,y0),q(b,x,y0); for(int n=y1-y0;n>0;n--) if(p.lee()&q.lee()&m) return true; } return false; }
    for(int y=y0;y<y1;y++) for(int x=x0;x<x1;x++) if(enMalla(a,x,y)&&enMalla(b,x,y)) return true; return false; }
// Los eventos preguntan lo mismo muchas veces por paso (95 % repetidas): se recuerda la ultima respuesta de cada pareja mientras ninguno cambie
struct Forma { uint32_t id=0; int x=0,y=0,w=0,h=0,hx=0,hy=0,img=0; float ang=0,ex=0,ey=0; bool es(const Obj* o) const { return id==o->id&&x==o->x&&y==o->y&&img==o->img&&w==o->w&&h==o->h&&hx==o->hx&&hy==o->hy&&ang==o->ang&&ex==o->ex&&ey==o->ey; } void pon(const Obj* o){ id=o->id; x=o->x; y=o->y; w=o->w; h=o->h; hx=o->hx; hy=o->hy; img=o->img; ang=o->ang; ex=o->ex; ey=o->ey; } };
struct Pareja { Forma a,b; bool r=false; }; static Pareja parejas[128];
bool Motor::choca(Obj* a,Obj* b){ int bx=b->x-b->hx,ax=a->x-a->hx; if(bx>=ax+a->w||ax>=bx+b->w||a->capa!=b->capa||a->duerme||b->duerme) return false; int x0=std::max(a->izq(),b->izq()),y0=std::max(a->arr(),b->arr()),x1=std::min(a->izq()+a->w,b->izq()+b->w),y1=std::min(a->arr()+a->h,b->arr()+b->h); if(x0>=x1||y0>=y1||a->img<=0||b->img<=0) return false; Pareja& p=parejas[(a->id*31u+b->id)&127]; if(p.a.es(a)&&p.b.es(b)) return p.r; p.r=cruzan(malla(a),malla(b),x0,y0,x1,y1); p.a.pon(a); p.b.pon(b); return p.r; }
struct Muro{ int x0,y0,x1,y1,i,obst; }; static const int COL=7; struct Rejilla { int nx=0,ny=0; std::vector<std::vector<Muro>> c; }; static std::vector<Rejilla> muros;
static bool tocaMuro(Obj* o,bool plat,int ax,int ay,int ox,int oy);
bool Motor::chocaFondo(Obj* o,bool plat){ if(o->img<=0) return false; CapaV& c=capas[o->capa]; int ox=sx,oy=sy; if(c.flags&1) ox=(int)((float)sx*c.cx); if(c.flags&2) oy=(int)((float)sy*c.cy); ox=sx-ox+c.dx; oy=sy-oy+c.dy;
    const int ax=o->izq()-ox,ay=o->arr()-oy; auto& u=o->uf; if(u.img==o->img&&u.x==ax&&u.y==ay&&u.w==o->w&&u.h==o->h&&u.capa==o->capa&&u.plat==plat&&u.ang==o->ang&&u.ex==o->ex&&u.ey==o->ey) return u.r;
    u.img=o->img; u.x=ax; u.y=ay; u.w=o->w; u.h=o->h; u.capa=o->capa; u.plat=plat; u.ang=o->ang; u.ex=o->ex; u.ey=o->ey; return u.r=tocaMuro(o,plat,ax,ay,ox,oy); }
static bool tocaMuro(Obj* o,bool plat,int ax,int ay,int ox,int oy){ auto& fondos=M.fondos;
    const int bx=ax+o->w,by=ay+o->h; Malla m; bool hecha=false;
    if((size_t)o->capa>=muros.size()) return false; auto& K=muros[o->capa]; if(K.c.empty()||bx<=ax||by<=ay) return false; auto col=[](int v,int n){ return std::max(0,std::min(n-1,(v>>COL)+1)); }; const int c0=col(ax,K.nx),c1=col(bx-1,K.nx),f0=col(ay,K.ny),f1=col(by-1,K.ny);
    for(int j=f0;j<=f1;j++) for(int k=c0;k<=c1;k++) for(const Muro& r:K.c[(size_t)j*K.nx+k]){ if(r.x0>=bx||r.y0>=by||r.x1<=ax||r.y1<=ay||(!plat&&r.obst==2)) continue; const Fondo& f=fondos[r.i]; if(!hecha){ m=malla(o); hecha=true; }
        int x0=std::max(ax,f.x),y0=std::max(ay,f.y),x1=std::min(bx,f.x+f.w),y1=std::min(by,f.y+f.h); const Filas* s=f.colis==1?nullptr:&M.silueta(f.img); if(s&&s->llena) s=nullptr; if(!s&&m.caja) return true; if(s&&(!s->w||!s->h)) continue;
        if(m.llana||m.caja){ const int sxI=s?(x0-f.x)%s->w:0; int sy2=s?(y0-f.y)%s->h-1:0;   /* la consola no divide por hardware: solo aqui */
            for(int y=y0;y<y1;y++){ if(s&&++sy2==s->h) sy2=0; int sx2=sxI; for(int x=x0;x<x1;){ int n=std::min(32,x1-x); if(s) n=std::min(n,s->w-sx2); uint32_t v=n>=32?~0u:(1u<<n)-1; if(!m.caja){ int fy=y+oy-m.y; if((unsigned)fy>=(unsigned)m.f->h) break; v&=m.f->trozo(x+ox-m.x,fy); } if(v&&s) v&=s->trozo(sx2,sy2); if(v) return true; x+=n; sx2+=n; if(s&&sx2==s->w) sx2=0; } } continue; }
        for(int y=y0;y<y1;y++) for(int x=x0;x<x1;x++){ if(s&&!s->en((x-f.x)%s->w,(y-f.y)%s->h)){ continue; } if(enMalla(m,x+ox,y+oy)) return true; } }
    return false; }
// Los muros de cada capa, repartidos en casillas de 128x128 pixeles (las del borde recogen lo de fuera)
static void reparteMuros(){ muros.assign(M.capas.size(),{}); for(size_t c=0;c<M.capas.size();c++){ if(M.fondosCapa[c].empty()) continue; auto& K=muros[c]; K.nx=(M.cu.w>>COL)+3; K.ny=(M.cu.h>>COL)+3; K.c.resize((size_t)K.nx*K.ny); auto col=[](int v,int n){ return std::max(0,std::min(n-1,(v>>COL)+1)); }; for(int i:M.fondosCapa[c]){ const Fondo& f=M.fondos[i]; if((f.obst!=1&&f.obst!=2)||f.w<=0||f.h<=0) continue; for(int j=col(f.y,K.ny);j<=col(f.y+f.h-1,K.ny);j++) for(int k=col(f.x,K.nx);k<=col(f.x+f.w-1,K.nx);k++) K.c[(size_t)j*K.nx+k].push_back({f.x,f.y,f.x+f.w,f.y+f.h,i,f.obst}); } } }
// ---- cuadros (escenas)
bool Motor::abrir(const std::string& dir){ dirDatos=dir; if(!dirDatos.empty()&&dirDatos.back()!='/'&&dirDatos.back()!='\\') dirDatos+='/'; ccn.cacheMedidas=plat::partida("../cache/medidas.bin"); plat::carpeta(plat::partida("../cache")); if(!ccn.abrir((dirDatos+"usagi.exe").c_str())) return false; glob.clear(); for(int v:ccn.glob) glob.push_back(Num(v)); glob.resize(std::max<size_t>(glob.size(),64)); globS.resize(64); return true; }
bool Motor::entra(int n){ if(!ccn.cuadro(n,cu)) return false; nCuadro=n; sigCuadro=-1; vuelta=0; primera=true; sx=sy=psx=psy=0; pend=false; plat::registro("[escena] %d %s %dx%d, %d objetos\n",n,cu.nombre.c_str(),cu.w,cu.h,(int)cu.inst.size());
    capas.clear(); for(auto& c:cu.capas){ CapaV v; v.flags=c.flags; v.cx=c.cx; v.cy=c.cy; v.vis=c.flags&0x10; if(c.flags&0x20000) v.vis=false; capas.push_back(v); } if(capas.empty()){ CapaV v; v.flags=0x10; v.cx=v.cy=1; v.vis=true; capas.push_back(v); }
    z[4]=-480; z[5]=-300; z[6]=cu.w+480; z[7]=cu.h+300; z[0]=z[4]; z[1]=z[5]; z[2]=ventW+64>cu.w?z[6]:ventW+64; z[3]=ventH+16>cu.h?z[7]:ventH+16;
    evCompila(); fondos.clear(); fondosCapa.assign(capas.size(),{});
    // Los fondos van por capa en el orden del editor; los objetos, en el orden de la lista
    for(size_t k=0;k<cu.inst.size();k++){ auto& i=cu.inst[k]; InfoObj* f=i.oi<(int)ccn.oi.size()?ccn.oi[i.oi]:nullptr; if(!f||f->tipo>1) continue; Fondo b; b.img=f->imagen; b.x=i.x; b.y=i.y; b.capa=std::min<int>(i.capa,(int)capas.size()-1); const Medida& m=ccn.medida(b.img); b.mosaico=f->tipo==0; b.w=b.mosaico?f->ancho:m.w; b.h=b.mosaico?f->alto:m.h; b.obst=f->obst; b.colis=f->colis; b.tinta=f->tinta&0xfff; b.filtro=f->tinta&0x1000?f->tintaP:b.tinta==1?0xffffff|(uint32_t)((f->tintaP&255)>=128?0:255-2*(f->tintaP&255))<<24:0xffffffff; if(b.tinta==1) b.tinta=0; if(b.tinta==0xd){ b.tinta=0; if(f->fx.size()>=16){ b.fxn=rS32(&f->fx[0])+1; b.fxp[0]=rF32(&f->fx[8]); b.fxp[1]=rF32(&f->fx[12]); } } if(b.img<0) continue; if(b.obst) fondosCapa[b.capa].push_back((int)fondos.size()); fondos.push_back(b); } reparteMuros();
    for(auto& i:cu.inst){ InfoObj* f=i.oi<(int)ccn.oi.size()?ccn.oi[i.oi]:nullptr; if(!f||f->tipo<2||(f->oe&0x20000)||i.padreT) continue; int x=i.x,y=i.y; crea(i.oi,&i,x,y,-1,i.capa,true); }
    for(auto* l:listas) if(l->n&&(ccn.oi[l->oi]->flags&4)){ auto it=persiste.find(l->oi); if(it==persiste.end()) continue; size_t k=0; for(Obj* o=l->prim;o&&k<it->second.size();o=o->sig,k++){ auto& g=it->second[k]; if(o->tipo==3){ o->txt=g.txt; o->parr=g.parr; o->txtCambia=true; } else if(o->tipo==7){ o->cnt=g.cnt; o->cmin=g.mi; o->cmax=g.ma; } else if(o->inf->oe&0x100){ for(int i=0;i<NVAL;i++) o->val[i]=g.val[i]; o->str=g.str; o->fl=g.fl; } } }
    dibEntra(); return true; }
void Motor::sale(){ evFin(); for(auto* l:listas) if(l->n&&(ccn.oi[l->oi]->flags&4)){ auto& v=persiste[l->oi]; v.clear(); for(Obj* o=l->prim;o;o=o->sig){ Guardado g; if(o->tipo==3){ g.txt=o->txt; g.parr=o->parr; } else if(o->tipo==7){ g.cnt=o->cnt; g.mi=o->cmin; g.ma=o->cmax; } else if(o->inf->oe&0x100){ g.val.assign(o->val,o->val+NVAL); g.str=o->str; g.fl=o->fl; } else continue; v.push_back(std::move(g)); } }
    matar.clear(); for(size_t i=0;i<hueco.size();i++) if(hueco[i]) quita(hueco[i]); hueco.clear(); nObj=0; for(auto* l:listas) delete l; listas.clear(); deOi.clear(); cuales.clear(); }
bool Motor::paso(){ if(fin) return false; tic++; uint32_t a=(uint32_t)((uint64_t)tic*1000/60); dtms=(int)(a-ms); ms=a; vuelta++; dondeVa=1;
    for(size_t i=0;i<hueco.size();i++) if(Obj* o=hueco[i]){ manejaObj(o); }
    evTic(); dondeVa=3; aplicaScroll();
    for(size_t i=0;i<matar.size();i++) if(hueco[matar[i]->num]==matar[i]) quita(matar[i]); matar.clear();
    for(Obj* o:hueco) if(o){ o->chAntes.swap(o->chAhora); o->chAhora.clear(); }
    primera=false; if(fin){ sale(); return false; } if(sigCuadro>=0){ int n=sigCuadro; sale(); if(!entra(n)){ plat::registro("[error] no existe la escena %d\n",n); return false; } } return true; }
