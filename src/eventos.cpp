// Eventos de Fusion 2: se compilan al entrar en cada escena y se ejecutan con las mismas reglas de seleccion que el original.
#include "motor.h"
#include "plat.h"
#include <algorithm>
#include <deque>
struct Nodo { uint8_t op,na; int16_t n,ol,idx; union{ int32_t i; double d; const U16* s; }; };
struct Ex { uint32_t ini=0; uint16_t nn=0; bool cte=false,fija=true; Num v; };       // fija: no depende de ningun objeto ni del azar
struct Pos { int16_t ol=NO,flags=0,x=0,y=0,pend=0,ang=0,capa=0,oi=-1; uint32_t dirs=0; enum{NO=-32768}; };
struct Cond { uint16_t op; uint8_t neg,cmp; int16_t ol,ol2; int32_t idx; int32_t est; const Ex* e; const Ex* e2; int32_t k; uint8_t kt; };   // kt 1: e es el entero fijo k; 2: texto fijo
struct Accion { uint16_t op; uint8_t rep,np; int16_t ol,ol2; int32_t idx; int32_t est; const Ex* e; const Ex* e2; const Ex* e3; };
struct Grupo { uint32_t c0=0,a0=0; uint16_t nc=0,na=0; bool una=false,apagado=false,conO=false; int32_t guardada=-2; };
struct Bloque { int id,padre; bool off,offPadre; std::vector<int> g,hijos; };
struct Bucle { std::u16string nom; std::vector<int> g; bool parar=false; };
enum { NO=-32768 };
#define OPC(t,n) ((uint16_t)((((t)+8)&63)<<9|((n)&511)))
static std::vector<Nodo> nodos; static std::deque<Ex> exs; static std::deque<U16> ctes; static std::vector<Pos> poss; static std::vector<Cond> conds; static std::vector<Accion> accs; static std::vector<Grupo> grupos;
static std::vector<Bloque> bloques; static std::vector<Bucle> bucles; static std::vector<int> lInicio,lFin,lTecla,lSiempre;
static uint32_t evN=1,accN=1,rondaN=0,marcaN=1; static int repetir=0,bucleAct=-1; static bool enAcc=false,orVacio=false,enOr=false; static std::vector<Lista*> tocadas;
static std::deque<U16> temp; static size_t nTemp=0;
const U16* evTexto(U16&& s){ if(nTemp==temp.size()) temp.emplace_back(); temp[nTemp]=std::move(s); return &temp[nTemp++]; }
size_t evMemoria(){ return nodos.capacity()*sizeof(Nodo)+exs.size()*sizeof(Ex)+conds.capacity()*sizeof(Cond)+accs.capacity()*sizeof(Accion)+grupos.capacity()*sizeof(Grupo)+ctes.size()*sizeof(U16); }
// ---------------------------------------------------------------- objetos en acciones
static Obj* sigLista(Lista& l,bool objAcc){
    if(l.acc==accN){ if(l.vuelta==rondaN) return l.cur; l.vuelta=rondaN; switch(l.modo){ case 0: return nullptr; case 1: l.mas=false; return l.cur;
            case 2: l.cur=l.sig; l.sig=l.cur->sel; if(!l.sig){ l.sig=l.sel; l.mas=false; } else l.mas=true; return l.cur; default: l.cur=l.sig; l.sig=l.cur->sig; if(!l.sig){ l.sig=l.prim; l.mas=false; } else l.mas=true; return l.cur; } }
    l.acc=accN; l.vuelta=rondaN; l.mas=false; if(l.ev==evN&&l.sel){ l.cur=l.sel; l.sig=l.cur->sel; l.modo=l.sig?2:1; l.mas=l.sig!=nullptr; return l.cur; }
    if((!objAcc||l.ev!=evN)&&l.prim){ l.cur=l.prim; l.sig=l.cur->sig; l.modo=l.sig?3:1; l.mas=l.sig!=nullptr; return l.cur; } l.modo=0; l.cur=nullptr; return nullptr; }
static Obj* busca(Cual& q,size_t desde,bool sel){ for(size_t i=desde;i<q.L.size();i++){ Lista* l=q.L[i]; if(sel){ if(l->ev==evN){ q.tocada=true; if(l->sel){ q.pos=i; return l->sel; } } } else if(l->prim){ q.pos=i; return l->prim; } } return nullptr; }
static Obj* sigCual(Cual& q,bool objAcc){
    if(q.acc==accN){ if(q.vuelta==rondaN) return q.cur; q.vuelta=rondaN; if(q.modo==0) return nullptr; if(q.modo==1){ q.mas=false; return q.cur; } bool s=q.modo==2; q.cur=q.sig; Obj* n=s?q.cur->sel:q.cur->sig; if(!n) n=busca(q,q.pos+1,s); q.mas=n!=nullptr; if(!n) n=busca(q,0,s); q.sig=n; return q.cur; }
    q.acc=accN; q.vuelta=rondaN; q.mas=false; q.tocada=false; bool s=true; Obj* o=busca(q,0,true); if(!o&&(!objAcc||!q.tocada)){ s=false; o=busca(q,0,false); } q.cur=o; if(!o){ q.modo=0; return nullptr; }
    Obj* n=s?o->sel:o->sig; if(!n) n=busca(q,q.pos+1,s); q.sig=n; q.modo=n?(s?2:3):1; q.mas=n!=nullptr; return o; }
static bool masObj; static Obj* siguiente(int ol,bool objAcc){ if(ol==NO) return nullptr; if(ol>=0){ Lista& l=*M.listas[ol]; Obj* o=sigLista(l,objAcc); masObj=l.mas; return o; } Cual& q=M.cuales[-ol-1]; Obj* o=sigCual(q,objAcc); masObj=q.mas; return o; }
static Obj* primero(int ol){ if(ol==NO) return nullptr; if(ol>=0){ Lista& l=*M.listas[ol]; return l.ev==evN&&l.sel?l.sel:l.prim; } Cual& q=M.cuales[-ol-1]; for(auto* l:q.L) if(l->ev==evN&&l->sel) return l->sel; for(auto* l:q.L) if(l->prim) return l->prim; return nullptr; }
Obj* evSiguiente(int ol){ return enAcc?siguiente(ol,false):primero(ol); }
int Motor::objs(int ol) const { if(ol==NO) return 0; if(ol>=0) return listas[ol]->n; int n=0; for(auto* l:cuales[-ol-1].L) n+=l->n; return n; }
// ---------------------------------------------------------------- expresiones
static Num opera(int op,const Num& a,const Num& b){
    if(a.t==1||b.t==1){ if(op==2&&a.t==1&&b.t==1) return Num(evTexto(aTxt(a)+aTxt(b))); return a; }
    if(a.t==0&&b.t==0&&op!=12) switch(op){ case 2: return Num((int)((uint32_t)a.i+(uint32_t)b.i)); case 4: return Num((int)((uint32_t)a.i-(uint32_t)b.i)); case 6: return Num((int)((uint32_t)a.i*(uint32_t)b.i)); case 8: return Num(b.i==0?0:b.i==-1?(int)(0u-(uint32_t)a.i):a.i/b.i); case 10: return Num(b.i==0||b.i==-1?0:a.i%b.i); case 14: return Num(a.i&b.i); case 16: return Num(a.i|b.i); case 18: return Num(a.i^b.i); default: return a; }
    double x=aDob(a),y=aDob(b); switch(op){ case 2: return Num(x+y); case 4: return Num(x-y); case 6: return Num(x*y); case 8: return Num(y==0?0.0:x/y); case 10: return Num(y==0?0.0:fmod(x,y)); case 12: return Num(b.t==0&&b.i==2?x*x:pow(x,y)); case 14: return Num(aEnt(a)&aEnt(b)); case 16: return Num(aEnt(a)|aEnt(b)); case 18: return Num(aEnt(a)^aEnt(b)); } return a; }
static U16 aCadena(const Num& a){ if(a.t==1) return aTxt(a); char b[48]; if(a.t==0) snprintf(b,sizeof b,"%i",a.i); else snprintf(b,sizeof b,"%g",a.d); U16 s; for(char* p=b;*p;p++) s+=(char16_t)*p; return s; }
static Num valor(const U16& s){ size_t i=0; while(i<s.size()&&s[i]==' ') i++; std::string t; for(;i<s.size()&&s[i]<128&&t.size()<60;i++) t+=(char)s[i]; if(t.empty()||!(t[0]=='-'||(t[0]>='0'&&t[0]<='9'))) return Num(0);
    if(t.size()>2&&t[0]=='0'&&(t[1]=='x'||t[1]=='X')) return Num((int)strtoul(t.c_str()+2,nullptr,16)); if(t.size()>2&&t[0]=='0'&&(t[1]=='b'||t[1]=='B')) return Num((int)strtoul(t.c_str()+2,nullptr,2));
    size_t k=t[0]=='-'?1:0; while(k<t.size()&&t[k]>='0'&&t[k]<='9') k++; bool dec=k<t.size()&&(t[k]=='.'||t[k]=='e'||t[k]=='E'||t[k]=='d'||t[k]=='D'); if(!dec){ long long v=strtoll(t.substr(0,k).c_str(),nullptr,10); if(v>=INT32_MIN&&v<=INT32_MAX) return Num((int)v); return Num((double)v); } for(char& c:t) if(c=='d'||c=='D') c='e'; return Num(strtod(t.c_str(),nullptr)); }
static double seno(double g){ double m=fmod(g,360); if(m<0) m+=360; if(m==0||m==180) return 0; if(m==90) return 1; if(m==270) return -1; return sin(m*0.017453292519943295); }
static double coseno(double g){ double m=fmod(g,360); if(m<0) m+=360; if(m==90||m==270) return 0; if(m==0) return 1; if(m==180) return -1; return cos(m*0.017453292519943295); }
static U16 parrafo(const Obj* o,int n){ const Bytes& p=o->inf->prop; if(p.size()<38) return U16(); int s=rU16(&p[36]); if(!s||(size_t)s+20>p.size()) return U16(); int c=rS32(&p[s+12]); if(c<=0) return U16(); if(n<0) n=0; if(n>=c) n=c-1; size_t q=(size_t)s+rS32(&p[s+16+4*n]); if(q+8>=p.size()) return U16(); return cad16(&p[q+8],p.size()-q-8); }
static int puntos(const Obj* o){ if(o->alto) return o->alto; int f=o->fuente; if(f>=0&&f<(int)M.ccn.fuentes.size()) return (int)(abs(M.ccn.fuentes[f].alto)*72/96.0+.5); return 10; }
static Num funcion(int n,const Num* a){ switch(n){
    case 1: return Num(M.azar(aEnt(a[0]))); case 65: { int x=aEnt(a[0]),y=aEnt(a[1]); if(y<x) std::swap(x,y); return Num(x+M.azar(y-x+1)); }
    case 4: return Num(evTexto(aCadena(a[0]))); case 5: return valor(aTxt(a[0])); case 10: return Num(seno(aDob(a[0]))); case 11: return Num(coseno(aDob(a[0]))); case 13: { double v=aDob(a[0]); return Num(v<0?0.0:sqrt(v)); }
    case 19: { const U16& s=aTxt(a[0]); int k=std::max(0,std::min(aEnt(a[1]),(int)s.size())); return Num(evTexto(s.substr(0,k))); }
    case 20: { const U16& s=aTxt(a[0]); int k=std::max(0,std::min(aEnt(a[1]),(int)s.size())); return Num(evTexto(s.substr(s.size()-k))); }
    case 21: { const U16& s=aTxt(a[0]); int p=std::max(0,std::min(aEnt(a[1]),(int)s.size())),k=std::max(0,std::min(aEnt(a[2]),(int)s.size()-p)); return Num(evTexto(s.substr(p,k))); }
    case 22: return Num((int)aTxt(a[0]).size()); case 28: return Num(aEnt(a[0]));
    case 40: case 41: { if(a[0].t==0&&a[1].t==0) return Num(n==40?std::min(a[0].i,a[1].i):std::max(a[0].i,a[1].i)); double x=aDob(a[0]),y=aDob(a[1]); return Num(n==40?std::min(x,y):std::max(x,y)); }
    case 42: return Num((aEnt(a[0])&255)|(aEnt(a[1])&255)<<8|(aEnt(a[2])&255)<<16);
    case 7: { static const U16 d=u"\u0001\\"; return Num(&d); }                       // carpeta del juego: marca que resuelve rutaLee/rutaEscribe
    case 47: { static const U16 s=u"\r\n"; return Num(&s); } } return Num(0); }
static Num sistema(int n){ int x=M.pend?M.psx:M.sx,y=M.pend?M.psy:M.sy; switch(n){ case 3: return Num(std::min(x+M.ventW,M.cu.w)); case 4: return Num(std::max(0,y)); case 5: return Num(std::min(y+M.ventH,M.cu.h)); case 6: return Num(M.cu.w); case 7: case 12: return Num(M.cu.h); } return Num(0); }
static Num sonidoE(int n,const Num* a){ switch(n){ case 1: { int h=M.ccn.sonidoPorNombre(utf8(aTxt(a[0]))); return Num(h<0?0:sonVolDe(h)); } case 7: return Num(sonPos(aEnt(a[0]))); case 9: return Num(sonDur(aEnt(a[0]))); } return Num(0); }
static Num objeto(const Obj* o,int n,int idx,const Num* a){ int x,y; switch(n){ case 1: return Num(o->y); case 2: return Num(o->fCua?o->fCua-1:o->cua); case 6: return Num(o->fDir?o->fDir-1:o->dir); case 7: return Num(o->izq()); case 8: return Num(o->izq()+o->w); case 9: return Num(o->arr()); case 10: return Num(o->arr()+o->h); case 11: return Num(o->x);
    case 14: return Num(o->fAn?o->fAn-1:o->an); case 16: return idx>=0&&idx<NVAL?o->val[idx]:Num(0); case 17: { int a=(int)(o->filtro>>24); return Num(o->conFiltro||o->fxn?(a?(255-a)>>1:128):0); } case 19: return Num(idx>=0&&idx<(int)o->str.size()?&o->str[idx]:&vacio);
    case 21: return Num(puntos(o)); case 25: M.puntoAccion(o,x,y); return Num(x); case 26: M.puntoAccion(o,x,y); return Num(y); case 27: return Num((int)(255-(o->filtro>>24))); case 28: { uint32_t f=o->filtro; return Num((int)((f>>16&255)|(f&0xff00)|(f&255)<<16)); }
    case 30: { int i=aEnt(a[0]); return i>=0&&i<NVAL?o->val[i]:Num(0); }
    case 80: return o->tipo==7?o->cnt:o->tipo==3?Num(o->parr+1):Num(0); case 81: return o->tipo==3?Num(&o->txt):Num((double)o->ex);   /* en un texto: 80 numero de parrafo, 81 texto de ahora */ case 82: if(o->tipo==3){ int i=aEnt(a[0]); return Num(i<0?&o->txt:evTexto(parrafo(o,i))); } return Num((double)o->ey); case 83: return Num((double)o->ang); } return Num(0); }
enum { K_CTE,K_GLO,K_GLOT,K_BIN,K_FUN,K_SIS,K_SON,K_VAL,K_X,K_Y,K_OBJ,K_CUANTOS,K_EXT };
static inline Num nodo(const Nodo& k,const Num* a){ switch(k.op){ case K_CTE: { Num r; r.t=k.n; if(k.n==1) r.s=k.s; else if(k.n==2) r.d=k.d; else r.i=k.i; return r; } case K_GLO: return (size_t)k.idx<M.glob.size()?M.glob[k.idx]:Num(0); case K_GLOT: return Num((size_t)k.idx<M.globS.size()?&M.globS[k.idx]:&vacio);
    case K_BIN: return opera(k.n,a[0],a[1]); case K_FUN: return funcion(k.n,a); case K_SIS: return sistema(k.n); case K_SON: return sonidoE(k.n,a); case K_CUANTOS: return Num(M.objs(k.ol)); }
    Obj* o=evSiguiente(k.ol); if(k.op==K_EXT) return extExp(k.i,k.n,o,a); if(!o) return k.n==19||((k.n==81||k.n==82)&&k.i==3)?Num(&vacio):Num(0);
    switch(k.op){ case K_VAL: return o->val[k.idx]; case K_X: return Num(o->x); case K_Y: return Num(o->y); default: return objeto(o,k.n,k.idx,a); } }
Num evExp(const Ex* e){ if(e->cte) return e->v; const Nodo* k=&nodos[e->ini]; if(e->nn==1) return nodo(*k,nullptr); Num p[24]; int s=0; for(const Nodo* f=k+e->nn;k<f;k++){ s-=k->na; p[s]=nodo(*k,p+s); s++; } return p[0]; }
int evEnt(const Ex* e){ return e->cte&&e->v.t==0?e->v.i:aEnt(evExp(e)); }
static inline bool compara(const Num& a,const Num& b,int c){ if(a.t==0&&b.t==0) switch(c){ case 0: return a.i==b.i; case 1: return a.i!=b.i; case 2: return a.i<=b.i; case 3: return a.i<b.i; case 4: return a.i>=b.i; default: return a.i>b.i; }
    if(a.t==1||b.t==1){ if(a.t!=b.t) return false; int r=aTxt(a).compare(aTxt(b)); switch(c){ case 0: return r==0; case 1: return r!=0; case 2: return r<=0; case 3: return r<0; case 4: return r>=0; default: return r>0; } }
    double x=aDob(a),y=aDob(b); switch(c){ case 0: return x==y; case 1: return x!=y; case 2: return x<=y; case 3: return x<y; case 4: return x>=y; default: return x>y; } }
// ---------------------------------------------------------------- compilacion
static std::unordered_map<int,int> cualDe; static std::unordered_map<std::string,int> avisos;
static void aviso(const char* que,int t,int n){ char b[64]; snprintf(b,sizeof b,"%s %d:%d",que,t,n); if(!avisos[b]++) plat::registro("[eventos] sin hacer: %s\n",b); }
static int olDe(int oi,int tipo){ if(oi&0x8000){ int id=oi&0x7fff,k=id*64+tipo; auto it=cualDe.find(k); if(it!=cualDe.end()) return it->second; Cual q; q.id=id; q.tipo=tipo; for(auto* l:M.listas){ if(l->tipo!=tipo) continue; for(int i=0;i<8;i++) if(M.ccn.oi[l->oi]->cual[i]==id){ q.L.push_back(l); break; } } M.cuales.push_back(std::move(q)); return cualDe[k]=-(int)M.cuales.size(); }
    auto it=M.deOi.find(oi); return it==M.deOi.end()?NO:it->second; }
struct Tok { int t,n; const uint8_t* d; };
static int aridad(int t,int n){ if(t==-1) switch(n){ case 1: case 4: case 5: case 10: case 11: case 13: case 22: case 28: return 1; case 19: case 20: case 40: case 41: case 65: return 2; case 21: case 42: return 3; default: return 0; } if(t==-2) return 1; if(t==2&&n==30) return 1; if(t==3&&n==82) return 1; if(t>=32) return extAridad(t,n); return 0; }
struct Compi { std::vector<Tok> T; size_t p=0; std::vector<Nodo> o; bool fija=true;
    static bool es(const Nodo& k){ return k.op==K_CTE; }
    void mete(Nodo k){ bool c=k.op==K_BIN||(k.op==K_FUN&&k.n!=1&&k.n!=65); if(c&&(int)o.size()>=k.na){ for(int i=0;i<k.na;i++) if(!es(o[o.size()-1-i])) c=false; if(c&&k.na){ Num a[4]; for(int i=0;i<k.na;i++) a[i]=nodo(o[o.size()-k.na+i],nullptr); Num r=nodo(k,a); o.resize(o.size()-k.na); o.push_back(cte(r)); return; } } o.push_back(k); }
    static Nodo cte(const Num& r){ Nodo k{}; k.op=K_CTE; k.n=(int16_t)r.t; if(r.t==1){ ctes.push_back(aTxt(r)); k.s=&ctes.back(); } else if(r.t==2) k.d=r.d; else k.i=r.i; return k; }
    void prim(){ if(p>=T.size()){ o.push_back(cte(Num(0))); return; } Tok k=T[p++]; if(k.t==-1&&k.n==-1){ expr(0); if(p<T.size()&&T[p].t==-1&&T[p].n==-2) p++; return; }
        if(k.t==-1&&k.n==0){ o.push_back(cte(Num((int)rS32(k.d)))); return; } if(k.t==-1&&k.n==23){ o.push_back(cte(Num(rF64(k.d)))); return; } if(k.t==-1&&k.n==3){ U16 s=cad16(k.d,4096); o.push_back(cte(Num(&s))); return; }
        if(k.t==0){ plat::registro("[eventos] operador suelto %d\n",k.n); o.push_back(cte(Num(0))); return; }
        int na=aridad(k.t,k.n); for(int i=0;i<na;i++){ expr(0); if(p<T.size()&&T[p].t==-1&&(T[p].n==-3||T[p].n==-2)) p++; else if(i+1<na||p<T.size()) plat::registro("[eventos] argumentos raros en %d:%d\n",k.t,k.n); }
        Nodo m{}; m.na=(uint8_t)na; m.n=(int16_t)k.n; m.ol=NO; if(k.t==-1){ if(k.n==24){ m.op=K_GLO; m.idx=(int16_t)rU16(k.d+4); } else if(k.n==50){ m.op=K_GLOT; m.idx=(int16_t)rU16(k.d+4); } else { m.op=K_FUN; if(k.n==1||k.n==65) fija=false; static const int si[]={1,4,5,7,10,11,13,19,20,21,22,28,40,41,42,47,65}; if(std::find(std::begin(si),std::end(si),k.n)==std::end(si)) aviso("expresion",k.t,k.n); } }
        else if(k.t==-2) m.op=K_SON; else if(k.t==-3) m.op=K_SIS;
        else { fija=false; m.ol=(int16_t)olDe(rU16(k.d),k.t); if(k.n==15||k.n==12){ m.op=K_CUANTOS; } else if(k.t>=32&&k.n>=80){ m.op=K_EXT; m.i=k.t; } else { m.op=K_OBJ; m.i=k.t; if(k.n==16||k.n==19){ m.idx=(int16_t)rU16(k.d+4); if(k.n==16) m.op=m.idx>=0&&m.idx<NVAL?K_VAL:K_OBJ; } else if(k.n==11) m.op=K_X; else if(k.n==1) m.op=K_Y; static const int si[]={1,2,3,6,7,8,9,10,11,14,16,17,19,21,25,26,27,28,30,80,81,82,83}; if(std::find(std::begin(si),std::end(si),k.n)==std::end(si)) aviso("expresion",k.t,k.n); } }
        mete(m); }
    void expr(int prec){ prim(); while(p<T.size()&&T[p].t==0&&T[p].n>prec){ int op=T[p++].n; expr(op); Nodo k{}; k.op=K_BIN; k.n=(int16_t)op; k.na=2; mete(k); } } };
static std::unordered_map<uint64_t,const Ex*> cteDe;   // constantes repetidas; se vacia en cada escena
static const Ex* compilaEx(const uint8_t* d,int n){ Compi c; int q=0; while(q+4<=n){ int t=rS16(d+q),k=rS16(d+q+2); if(t==0&&k==0) break; if(q+6>n) break; int z=rU16(d+q+4); c.T.push_back({t,k,d+q+6}); q+=std::max(z,6); } c.expr(0); if(c.p<c.T.size()) plat::registro("[eventos] sobran %d trozos en una expresion\n",(int)(c.T.size()-c.p));
    Ex e; e.nn=(uint16_t)c.o.size(); e.fija=c.fija; if(c.o.size()==1&&c.o[0].op==K_CTE){ e.cte=true; e.v=nodo(c.o[0],nullptr); if(e.v.t==0||e.v.t==2){ uint64_t h=e.v.t==0?(uint32_t)e.v.i:(uint64_t)rU32((const uint8_t*)&e.v.d)<<32^rU32((const uint8_t*)&e.v.d+4)^0x9e3779b97f4a7c15ull; auto it=cteDe.find(h); if(it!=cteDe.end()&&it->second->v.t==e.v.t&&(e.v.t==0?it->second->v.i==e.v.i:it->second->v.d==e.v.d)) return it->second; exs.push_back(e); return cteDe[h]=&exs.back(); } }
    else { e.ini=(uint32_t)nodos.size(); nodos.insert(nodos.end(),c.o.begin(),c.o.end()); } exs.push_back(e); return &exs.back(); }
static const Ex* exCte(const Num& v){ Ex e; e.cte=true; e.v=v; if(v.t==1){ ctes.push_back(aTxt(v)); e.v.s=&ctes.back(); } exs.push_back(e); return &exs.back(); }
static int sonidoDe(const uint8_t* d,int n){ int h=M.ccn.sonidoPorNombre(utf8(cad16(d+4,n>4?n-4:0))); return h>=0?h:rU16(d); }
static int posDe(const uint8_t* d,bool crea){ Pos p; int par=rS16(d); p.flags=rS16(d+2); p.x=rS16(d+4); p.y=rS16(d+6); p.pend=rS16(d+8); p.ang=rS16(d+10); p.dirs=rU32(d+12); p.capa=rS16(d+20); p.ol=par==-1?(int16_t)NO:(int16_t)olDe(rU16(d),rS16(d+16)); if(par==-1) p.flags|=0x4000; if(crea) p.oi=(int16_t)rU16(d+24); poss.push_back(p); return (int)poss.size()-1; }
static std::u16string minus(U16 s){ for(auto& c:s) if(c>='A'&&c<='Z') c+=32; return s; }
static int bucleDe(const U16& s){ auto m=minus(s); for(size_t i=0;i<bucles.size();i++) if(bucles[i].nom==m) return (int)i; Bucle b; b.nom=m; bucles.push_back(b); return (int)bucles.size()-1; }
struct Par { const uint8_t* d; int n; };
template<class T> static void params(T& r,const uint8_t* p,int np,int t,int num,bool accion){ const Ex* e[3]={}; int ne=0; for(int i=0;i<np;i++){ int z=rU16(p),c=rS16(p+2); const uint8_t* d=p+4; int n=z-4; p+=z;
        switch(c){ case 23: case 46: if constexpr(std::is_same<T,Cond>::value) r.cmp=(uint8_t)rU16(d); /* sigue */ case 22: case 45: case 27: case 15: case 25: if(c==25&&t!=2) break; if(c==25) break; if(ne<3) e[ne++]=compilaEx(d+2,n-2); break;
            case 50: case 49: case 61: case 58: case 10: r.idx=rS16(d); break; case 26: r.idx=rS16(d); break; case 1: r.ol2=(int16_t)olDe(rU16(d+2),rS16(d+4)); break; case 29: r.idx=(int)rU32(d); break; case 24: r.idx=(int)(rU32(d)&0xffffff); break;
            case 9: r.idx=posDe(d,true); break; case 16: r.idx=posDe(d,false); break; case 6: case 35: r.idx=sonidoDe(d,n); break; case 14: r.idx=rS16(d); break; case 2: case 13: r.idx=rS32(d); break; case 31: r.idx=rS16(d); break; case 39: r.idx=rS16(d+4); break; case 47: r.idx=rU16(d); break;
            case 64: { U16 s=cad16(d,n); if(ne<3) e[ne++]=exCte(Num(&s)); break; } case 38: case 43: break; default: aviso("parametro",c,num); } }
    r.e=e[0]; r.e2=e[1]; if constexpr(std::is_same<T,Accion>::value){ r.e3=e[2]; r.np=(uint8_t)ne; } }
static void limita(const Cond& c,int n){ int k=n==-4||n==-14?0x100:n==-13?0x200:n==-11||n==-12?0x400:0; if(!k) return; auto pon=[&](int ol){ if(ol==NO) return; if(ol>=0) M.listas[ol]->lim|=k; else for(auto* l:M.cuales[-ol-1].L) l->lim|=k; }; pon(c.ol); if(k==0x100) pon(c.ol2); }
static void apunta(int g,const Cond& c,const uint8_t* bruto){ int t=rS16(bruto+2),n=rS16(bruto+4); if(t==-3&&n==-1) lInicio.push_back(g); else if(t==-3&&n==-2) lFin.push_back(g); else if(t==-6&&n==-9) lTecla.push_back(g);
    else if(t==-1&&n==-16){ auto& v=bucles[c.idx].g; if(v.empty()||v.back()!=g) v.push_back(g); }
    else if(t==2&&(n==-2||n==-14||n==-13)){ auto pon=[&](int ol,int que){ if(ol==NO) return; auto uno=[&](Lista* l){ auto& v=que==-2?l->finAnim:que==-14?l->choque:l->choqueFondo; if(que==-14) l->choca=true; if(v.empty()||v.back()!=g) v.push_back(g); }; if(ol>=0) uno(M.listas[ol]); else for(auto* l:M.cuales[-ol-1].L) uno(l); }; pon(c.ol,n); if(n==-14) pon(c.ol2,n); }
    else if(t==47||t==51) {} else lSiempre.push_back(g); }
void evCompila(){ nodos.clear(); cteDe.clear(); exs.clear(); ctes.clear(); poss.clear(); conds.clear(); accs.clear(); grupos.clear(); bloques.clear(); bucles.clear(); lInicio.clear(); lFin.clear(); lTecla.clear(); lSiempre.clear(); cualDe.clear(); M.cuales.clear(); temp.clear(); nTemp=0; bucleAct=-1;
    std::vector<int> ois; for(auto& i:M.cu.inst) if(i.oi<(int)M.ccn.oi.size()&&M.ccn.oi[i.oi]&&M.ccn.oi[i.oi]->tipo>=2) ois.push_back(i.oi);
    const Bytes& d=M.cu.ev; size_t q=0; std::vector<size_t> G; while(q+4<=d.size()){ if(!memcmp(&d[q],"ER>>",4)){ q+=4+6+34; int nq=rU16(&d[q]); q+=2+4*nq; } else if(!memcmp(&d[q],"ERes",4)) q+=8; else if(!memcmp(&d[q],"ERev",4)){ size_t e=q+8+rU32(&d[q+4]); q+=8; while(q<e){ int z=abs(rS16(&d[q])); if(!z) break; G.push_back(q); q+=z; } } else break; }
    for(size_t g:G){ int nc=d[g+2],na=d[g+3]; size_t p=g+16; for(int i=0;i<nc+na;i++){ if(i>=nc&&rS16(&d[p+2])==-5){ int o=rU16(&d[p+14+4+24]); if(o<(int)M.ccn.oi.size()&&M.ccn.oi[o]) ois.push_back(o); } p+=rU16(&d[p]); } }
    std::sort(ois.begin(),ois.end()); ois.erase(std::unique(ois.begin(),ois.end()),ois.end()); for(int o:ois){ auto* l=new Lista; l->oi=o; l->tipo=M.ccn.oi[o]->tipo; M.deOi[o]=(int)M.listas.size(); M.listas.push_back(l); }
    std::vector<int> pila; std::vector<std::pair<int,int>> porId; int quitados=0; nodos.reserve(60000); conds.reserve(14000); accs.reserve(17000); grupos.reserve(5300);
    for(size_t g:G){ int nc=d[g+2],na=d[g+3]; const uint8_t* p=&d[g+16]; int t0=rS16(p+2),n0=rS16(p+4);
        if(t0==-1&&n0==-10){ Bloque b; const uint8_t* x=p+16+4; b.id=rU16(x+2); b.off=rU16(x)&1; b.padre=pila.empty()?-1:pila.back(); b.offPadre=b.padre>=0&&(bloques[b.padre].off||bloques[b.padre].offPadre); int k=(int)bloques.size(); bloques.push_back(b); if(b.padre>=0) bloques[b.padre].hijos.push_back(k); porId.push_back({b.id,k}); pila.push_back(k); continue; }
        if(t0==-1&&n0==-11){ if(!pila.empty()) pila.pop_back(); continue; }
        const uint8_t* x=p; bool nunca=false; for(int i=0;i<nc;i++){ if(rS16(x+2)==-1&&rS16(x+4)==-2) nunca=true; x+=rU16(x); } if(nunca){ quitados++; continue; }
        Grupo r; r.c0=(uint32_t)conds.size(); int gi=(int)grupos.size(); x=p; bool primera=true; std::vector<std::pair<Cond,const uint8_t*>> prim;
        for(int i=0;i<nc;i++,x+=rU16(x)){ int t=rS16(x+2),n=rS16(x+4); Cond c{}; c.op=OPC(t,-n); c.neg=x[11]&1; c.ol=c.ol2=NO; if(t>=2) c.ol=(int16_t)olDe(rU16(x+6),t); params(c,x+16,x[12],t,n,false); if(t==-1&&n==-16) c.idx=bucleDe(c.e?aTxt(c.e->v):vacio); if(t==-1&&n==-24) r.conO=true; if(t>=2) limita(c,n); if(primera) prim.push_back({c,x}); primera=t==-1&&n==-24; if(c.e&&c.e->cte){ if(c.e->v.t==0){ c.kt=1; c.k=c.e->v.i; } else if(c.e->v.t==1&&c.e->v.s) c.kt=2; } conds.push_back(c); }
        r.nc=(uint16_t)nc; r.a0=(uint32_t)accs.size(); for(int i=0;i<na;i++,x+=rU16(x)){ int t=rS16(x+2),n=rS16(x+4); Accion a{}; a.op=OPC(t,n); a.ol=a.ol2=NO; if(t>=2) a.ol=(int16_t)olDe(rU16(x+6),t); params(a,x+14,x[12],t,n,true); if(t==-1&&(n==14||n==15)) a.idx=bucleDe(a.e?aTxt(a.e->v):vacio); accs.push_back(a); } r.na=(uint16_t)na;
        if(!pila.empty()){ bloques[pila.back()].g.push_back(gi); r.apagado=bloques[pila.back()].off||bloques[pila.back()].offPadre; } grupos.push_back(r); for(auto& c:prim) apunta(gi,c.first,c.second); }
    for(auto* l:M.listas) l->enCual.clear(); for(size_t q=0;q<M.cuales.size();q++) for(auto* l:M.cuales[q].L) l->enCual.push_back((int)q);
    for(auto* v:{&lSiempre,&lInicio,&lFin}) v->erase(std::unique(v->begin(),v->end()),v->end());
    for(auto& a:accs) if(a.op==OPC(-1,6)||a.op==OPC(-1,7)){ int k=-1; for(auto& i:porId) if(i.first==a.idx) k=i.second; a.idx=k; }
    plat::registro("[eventos] %d grupos (%d nunca), %d condiciones, %d acciones, %d listas, %u KB\n",(int)grupos.size(),quitados,(int)conds.size(),(int)accs.size(),(int)M.listas.size(),(unsigned)(evMemoria()>>10)); }
static void apaga(int b,bool off){ Bloque& k=bloques[b]; bool e=k.off||off; for(int g:k.g) grupos[g].apagado=e; for(int h:k.hijos){ bloques[h].offPadre=e; apaga(h,e); } }
// ---------------------------------------------------------------- seleccion
static inline bool comparaE(int a,int b,int c){ switch(c){ case 0: return a==b; case 1: return a!=b; case 2: return a<=b; case 3: return a<b; case 4: return a>=b; default: return a>b; } }
static inline void toca(Lista& l){ if(l.ev==evN) return; l.ev=evN; if(orVacio) l.sel=nullptr; else { l.sel=l.prim; for(Obj* o=l.prim;o;o=o->sig) o->sel=o->sig; } if(enOr) tocadas.push_back(&l); }
template<class F> static bool filtraL(Lista& l,F f,bool neg){ if(l.ev!=evN&&!orVacio){ l.ev=evN; if(enOr) tocadas.push_back(&l); Obj** u=&l.sel; Obj* sig; l.sel=l.prim; (void)sig; Obj* o=l.prim; while(o){ o->sel=o->sig; if(f(o)!=neg){ u=&o->sel; } else *u=o->sel; o=o->sig; } return l.sel; }
    toca(l); Obj** u=&l.sel; while(Obj* o=*u){ if(f(o)!=neg) u=&o->sel; else *u=o->sel; } return l.sel; }
// En un grupo de objetos solo cuentan las listas con algo dentro: una vacia da lo mismo tocada que sin tocar
static const std::vector<Lista*>& llenas(int ol){ Cual& q=M.cuales[-ol-1]; if(q.viejo){ q.viejo=false; q.V.clear(); for(auto* l:q.L) if(l->n) q.V.push_back(l); } return q.V; }
template<class F> static bool filtra(int ol,F f,bool neg){ if(ol==NO) return false; if(ol>=0) return filtraL(*M.listas[ol],f,neg); bool r=false; for(auto* l:llenas(ol)) if(filtraL(*l,f,neg)) r=true; return r; }
template<class F> static bool filtraC(const Cond& c,F v){ if(c.kt!=1&&(c.e->cte||c.e->fija)){ Num b=evExp(c.e); int k=c.cmp; return filtra(c.ol,[&](Obj* o){ return compara(v(o),b,k); },c.neg); } if(c.kt==1){ int b=c.k,m=c.cmp; return filtra(c.ol,[=](Obj* o){ const Num a=v(o); return a.t==0?comparaE(a.i,b,m):compara(a,Num(b),m); },c.neg); } return filtra(c.ol,[&](Obj* o){ return compara(v(o),evExp(c.e),c.cmp); },c.neg); }
static void agrega(Obj* o){ Lista& l=*o->li; if(l.ev!=evN){ l.ev=evN; l.sel=o; o->sel=nullptr; if(enOr) tocadas.push_back(&l); return; } Obj** u=&l.sel; while(*u){ if(*u==o) return; u=&(*u)->sel; } *u=o; o->sel=nullptr; }
static bool vacias(int ol){ auto v=[](Lista* l){ return l->ev==evN?!l->sel:orVacio||!l->prim; }; if(ol==NO) return true; if(ol>=0) return v(M.listas[ol]); for(auto* l:llenas(ol)) if(!v(l)) return false; return true; }
static bool solapa(const Cond& c){ if(!enOr&&vacias(c.ol)) return false;   /* sin nadie que choque el grupo acaba aqui */
    // Tramos de rectangulos del otro lado: los de una lista entera estan guardados; los de una ya filtrada se copian
    static std::vector<Caja> B; static std::vector<std::pair<const Caja*,int>> T; static std::vector<Obj*> dados; B.clear(); T.clear(); auto pon=[](std::vector<Caja>& v,Obj* o){ int x=o->izq(),y=o->arr(); v.push_back({x,y,x+o->w,y+o->h,o}); };
    auto mete=[&](Lista* l){ if(l->ev==evN){ for(Obj* o=l->sel;o;o=o->sel) pon(B,o); } else if(!orVacio&&l->prim){ if(!l->cajasV){ l->cajasV=true; l->cajas.clear(); for(Obj* o=l->prim;o;o=o->sig) pon(l->cajas,o); } T.push_back({l->cajas.data(),(int)l->cajas.size()}); } };
    if(c.ol2==NO) return c.neg&&filtra(c.ol,[](Obj*){ return true; },false); if(c.ol2>=0) mete(M.listas[c.ol2]); else for(auto* l:llenas(c.ol2)) mete(l); if(!B.empty()) T.push_back({B.data(),(int)B.size()});
    if(T.empty()&&!c.neg){ if(c.ol!=NO) filtra(c.ol,[](Obj*){ return false; },false); return false; } dados.clear();
    bool r=filtra(c.ol,[&](Obj* a){ if(a->destr) return false; bool h=false; const int ax=a->izq(),ay=a->arr(),aw=ax+a->w,ah=ay+a->h; for(auto& t:T) for(const Caja *b=t.first,*f=b+t.second;b<f;b++) if(b->x<aw&&b->x1>ax&&b->y<ah&&b->y1>ay&&b->o!=a&&!b->o->destr&&M.choca(a,b->o)){ h=true; if(!(b->o->marca&2)){ b->o->marca|=2; dados.push_back(b->o); } } return h; },c.neg);
    if(r&&c.ol2!=c.ol){ bool n=c.neg; filtra(c.ol2,[&](Obj* b){ return ((b->marca&2)!=0)!=n; },false); } for(Obj* o:dados) o->marca&=~2; return r; }
static uint32_t claveCh(const Obj* o,int g){ return o->id*8191u+(uint32_t)g+1; }
static bool yaEsta(Obj* o,uint32_t k){ bool n=std::find(o->chAhora.begin(),o->chAhora.end(),k)!=o->chAhora.end(); if(n) return true; o->chAhora.push_back(k); return std::find(o->chAntes.begin(),o->chAntes.end(),k)!=o->chAntes.end(); }
static bool enOl(int ol,const Obj* o){ if(ol==NO) return false; if(ol>=0) return M.listas[ol]==o->li; for(auto* l:M.cuales[-ol-1].L) if(l==o->li) return true; return false; }
// condicion que dispara: con el objeto que la provoca
static bool dispara(const Cond& c,int g,Obj* o,int dato,Obj* otro){ switch(c.op){ case OPC(-1,16): return c.idx==bucleAct; case OPC(-3,1): case OPC(-3,2): case OPC(-6,9): return true;
    case OPC(2,2): if(!enOl(c.ol,o)||(c.e?evEnt(c.e):c.idx)!=dato) return false; agrega(o); return true; case OPC(2,13): if(!enOl(c.ol,o)) return false; if(yaEsta(o,claveCh(o,g))) return false; agrega(o); return true;
    case OPC(2,14): { if(!((enOl(c.ol,o)&&enOl(c.ol2,otro))||(enOl(c.ol,otro)&&enOl(c.ol2,o)))) return false; if(yaEsta(o,claveCh(otro,g))||yaEsta(otro,claveCh(o,g))) return false; agrega(o); agrega(otro); return true; } } return false; }
static bool evalua(Cond& c,Grupo& g){ dondeVa=1u<<16|c.op; switch(c.op){
    case OPC(-1,1): return true; case OPC(-1,7): if(!g.una){ g.una=true; g.guardada=-2; } return true;
    case OPC(-1,3): return compara(evExp(c.e),evExp(c.e2),c.cmp)!=(bool)c.neg;
    case OPC(-1,20): return compara(Num((size_t)c.idx<M.globS.size()?&M.globS[c.idx]:&vacio),evExp(c.e),c.cmp)!=(bool)c.neg;
    case OPC(-1,28): case OPC(-1,29): case OPC(-1,30): case OPC(-1,31): case OPC(-1,32): case OPC(-1,33): { if(c.kt==1&&(size_t)c.idx<M.glob.size()&&M.glob[c.idx].t==0) return comparaE(M.glob[c.idx].i,c.k,c.cmp)!=(bool)c.neg; return compara((size_t)c.idx<M.glob.size()?M.glob[c.idx]:Num(0),evExp(c.e),c.cmp)!=(bool)c.neg; }
    case OPC(-1,16): return false; case OPC(-3,1): return M.primera;
    case OPC(-2,1): return sonSuena(c.idx)==(bool)c.neg; case OPC(-2,8): return sonCanal(evEnt(c.e))==(bool)c.neg;
    case OPC(-4,4): c.est-=M.dtms; if(c.est<1){ c.est+=c.idx; if(c.est<1) c.est=c.idx; return true; } return false;
    case OPC(-4,8): if(c.est==0){ c.est=c.idx; return false; } c.est-=M.dtms; if(c.est<=0){ c.est=std::max(1,c.idx); return true; } return false;
    case OPC(-6,1): return (M.ent.tecla[c.idx&255]&&M.ent.pulsada[c.idx&255]==M.tic)!=(bool)c.neg; case OPC(-6,2): return (M.ent.tecla[c.idx&255]!=0)!=(bool)c.neg;
    case OPC(2,42): case OPC(2,43): case OPC(2,27): { int i=c.idx; if((unsigned)i>=NVAL) return filtraC(c,[](Obj*){ return Num(0); }); if(c.kt==1){ int k=c.k,m=c.cmp; return filtra(c.ol,[=](Obj* o){ const Num& v=o->val[i]; if(v.t==0) switch(m){ case 0: return v.i==k; case 1: return v.i!=k; case 2: return v.i<=k; case 3: return v.i<k; case 4: return v.i>=k; default: return v.i>k; } return compara(v,Num(k),m); },c.neg); } return filtraC(c,[i](Obj* o){ return o->val[i]; }); }
    case OPC(2,24): case OPC(2,25): { if(c.kt==1||c.e->fija){ int b=c.kt==1?c.k:evEnt(c.e); uint32_t m=(unsigned)b<32?1u<<b:0; return filtra(c.ol,[m](Obj* o){ return (o->fl&m)!=0; },(c.op==OPC(2,24))!=(bool)c.neg); } return filtra(c.ol,[&](Obj* o){ int b=evEnt(c.e); return (unsigned)b<32&&(o->fl>>b&1); },(c.op==OPC(2,24))!=(bool)c.neg); }
    case OPC(2,17): case OPC(3,17): case OPC(7,17): return filtraC(c,[](Obj* o){ return Num(o->x); }); case OPC(2,16): case OPC(3,16): case OPC(7,16): return filtraC(c,[](Obj* o){ return Num(o->y); });
    case OPC(2,36): { size_t i=(size_t)c.idx; if(c.kt==2&&c.cmp<2){ const U16& k=*c.e->v.s; bool ig=c.cmp==0; return filtra(c.ol,[&,i,ig](Obj* o){ const U16& s=i<o->str.size()?o->str[i]:vacio; return (s.size()==k.size()&&s==k)==ig; },c.neg); } return filtraC(c,[i](Obj* o){ return Num(i<o->str.size()?&o->str[i]:&vacio); }); }
    case OPC(2,4): return solapa(c); case OPC(2,23): return filtra(c.ol,[](Obj* o){ return M.chocaFondo(o,true); },c.neg);
    case OPC(2,8): case OPC(3,8): { uint32_t m=(uint32_t)c.idx; return filtra(c.ol,[m](Obj* o){ return (m>>(o->dir&31)&1)!=0; },c.neg); }
    case OPC(2,1): return filtraC(c,[](Obj* o){ return Num(o->fCua?o->fCua-1:o->cua); });
    case OPC(2,3): { const Ex* e=c.e; int i=c.idx; return filtra(c.ol,[&](Obj* o){ return (e?evEnt(e):i)==o->an&&o->ncua!=0; },c.neg); } case OPC(2,2): { int i=c.idx; return filtra(c.ol,[i](Obj* o){ return i==o->an&&o->ncua==0; },c.neg); }
    case OPC(2,28): case OPC(3,28): case OPC(7,28): return filtra(c.ol,[](Obj* o){ return !M.visible(o); },c.neg); case OPC(2,29): case OPC(3,29): case OPC(7,29): return filtra(c.ol,[](Obj* o){ return M.visible(o); },c.neg);
    case OPC(2,32): case OPC(3,32): case OPC(7,32): return compara(Num(M.objs(c.ol)),evExp(c.e),c.cmp)!=(bool)c.neg;
    case OPC(7,15): case OPC(7,81): if(c.op==OPC(7,81)) return filtraC(c,[](Obj* o){ return o->cnt; }); return filtraC(c,[](Obj* o){ return Num((int)(o->conFiltro?(255-(o->filtro>>24))>>1:0)); });
    } int t=(c.op>>9)-8; if(t>=32){ const Ex* p[2]={c.e,c.e2}; return filtra(c.ol,[&](Obj* o){ return extCond(t,-(int)(c.op&511),o,p,c.e2?2:c.e?1:0,c.ol2); },c.neg); }
    aviso("condicion",t,-(int)(c.op&511)); return false; }
// Selecciones que usa la extension Select: se queda con un solo objeto
bool evSoloUno(int ol,double (*v)(Obj*,int),int idx,bool mayor){ Obj* m=nullptr; double mv=0; auto L=[&](Lista* l){ bool t=l->ev==evN; for(Obj* o=t?l->sel:(orVacio?nullptr:l->prim);o;o=t?o->sel:o->sig){ double x=v(o,idx); if(!m||(mayor?x>mv:x<mv)){ m=o; mv=x; } } }; auto P=[&](Lista* l){ if(l->ev!=evN){ l->ev=evN; if(enOr) tocadas.push_back(l); } if(m&&m->li==l){ l->sel=m; m->sel=nullptr; } else l->sel=nullptr; };
    if(ol==NO) return false; if(ol>=0){ L(M.listas[ol]); P(M.listas[ol]); } else { for(auto* l:M.cuales[-ol-1].L) L(l); for(auto* l:M.cuales[-ol-1].L) P(l); } return m!=nullptr; }
// ---------------------------------------------------------------- acciones
static bool posicion(const Pos& p,int& x,int& y,int& dir,int& capa){ dir=-1; if(p.flags&0x4000){ x=p.x; y=p.y; capa=p.capa; if(!(p.flags&8)) dir=M.dirAzar(p.dirs); masObj=false; return true; }
    Obj* o=siguiente(p.ol,false); if(!o) return false; x=o->x; y=o->y; capa=o->capa; if(p.flags&2) M.puntoAccion(o,x,y);
    if(p.flags&1){ int a=(p.ang+o->dir)&31; double r=a*0.19634954084936207; int c=(int)lround(cos(r)*256),s=(int)lround(-sin(r)*256); x+=c*p.pend/256; y+=s*p.pend/256; } else { x+=p.x; y+=p.y; }
    if(!(p.flags&8)) dir=p.flags&4?o->dir:M.dirAzar(p.dirs); return true; }
static void ponCont(Obj* o,Num v){ if(o->tipo!=7) return; if(v.t==1) return; if(o->cnt.t==0&&v.t==2) o->cnt=Num((double)o->cnt.i); if(o->cnt.t==2){ double d=aDob(v); o->cnt=Num(std::max(o->cmin,std::min(o->cmax,d))); } else { double d=std::max(o->cmin,std::min(o->cmax,(double)v.i)); o->cnt=Num((int)d); } }
static void corre(Grupo& g);
static void ejecutaGrupo(int gi,Obj* o,int dato,Obj* otro,bool disp);
static void bucle(int b,int n){ Bucle& k=bucles[b]; k.parar=false; uint32_t r=rondaN; int rep=repetir,ant=bucleAct; for(int i=0;n<0||i<n;i++){ bucleAct=b; enAcc=false; for(size_t j=0;j<k.g.size();j++) ejecutaGrupo(k.g[j],nullptr,0,nullptr,true); if(k.parar) break; if(M.fin) break; } bucleAct=ant; rondaN=r; repetir=rep; enAcc=true; }
static inline void repite(Accion& a){ if(masObj){ a.rep=1; repetir=1; } }
#define OB Obj* o=siguiente(a.ol,true); if(!o) return; repite(a)
static void ejecuta(Accion& a){ dondeVa=2u<<16|a.op; switch(a.op){
    case OPC(-1,0): return; case OPC(-1,3): case OPC(-1,27): if((size_t)a.idx<M.glob.size()) M.glob[a.idx]=evExp(a.e); return; case OPC(-1,31): if((size_t)a.idx<M.glob.size()) M.glob[a.idx]=opera(2,M.glob[a.idx],evExp(a.e)); return; case OPC(-1,35): if((size_t)a.idx<M.glob.size()) M.glob[a.idx]=opera(4,M.glob[a.idx],evExp(a.e)); return;
    case OPC(-1,19): if((size_t)a.idx<M.globS.size()){ U16 s=aTxt(evExp(a.e)); M.globS[a.idx]=std::move(s); } return;
    case OPC(-1,6): if(a.idx>=0&&bloques[a.idx].off){ bloques[a.idx].off=false; if(!bloques[a.idx].offPadre) apaga(a.idx,false); } return; case OPC(-1,7): if(a.idx>=0&&!bloques[a.idx].off){ bloques[a.idx].off=true; apaga(a.idx,true); } return;
    case OPC(-1,14): bucle(a.idx,evEnt(a.e2)); return; case OPC(-1,15): bucles[a.idx].parar=true; return;
    case OPC(-2,0): sonToca(a.idx,0,1); return; case OPC(-2,1): sonParaTodo(); return; case OPC(-2,4): sonToca(a.idx,0,evEnt(a.e)); return; case OPC(-2,6): sonParaMuestra(a.idx); return; case OPC(-2,11): sonToca(a.idx,evEnt(a.e),1); return; case OPC(-2,12): sonToca(a.idx,evEnt(a.e),evEnt(a.e2)); return;
    case OPC(-2,13): sonPausa(evEnt(a.e),true); return; case OPC(-2,15): sonPara(evEnt(a.e)); return; case OPC(-2,17): sonVol(evEnt(a.e),evEnt(a.e2)); return; case OPC(-2,20): sonVolGeneral(evEnt(a.e)); return; case OPC(-2,21): sonVolMuestra(a.idx,evEnt(a.e)); return; case OPC(-2,24): sonPausa(0,true); return; case OPC(-2,25): sonPausa(0,false); return;
    case OPC(-2,28): sonArchivo(aTxt(evExp(a.e)),evEnt(a.e2),1); return; case OPC(-2,29): sonArchivo(aTxt(evExp(a.e)),evEnt(a.e2),evEnt(a.e3)); return; case OPC(-2,32): sonFrec(evEnt(a.e),evEnt(a.e2)); return; case OPC(-2,33): sonFrecMuestra(a.idx,evEnt(a.e)); return;
    case OPC(-3,2): M.sigCuadro=a.e?evEnt(a.e)-1:(unsigned)a.idx<M.ccn.orden.size()?M.ccn.orden[a.idx]:a.idx; return; case OPC(-3,4): M.fin=true; return; case OPC(-3,8): M.centra(evEnt(a.e),0,1); return; case OPC(-3,9): M.centra(0,evEnt(a.e),2); return; case OPC(-3,14): case OPC(-3,15): case OPC(-3,16): case OPC(-3,19): case OPC(-3,20): case OPC(-6,0): case OPC(-6,1): return;
    case OPC(-5,0): { const Pos& p=poss[a.idx]; int x,y,d,c; if(!posicion(p,x,y,d,c)) return; repite(a); if(Obj* o=M.crea(p.oi,nullptr,x,y,d,c,false)) agrega(o); return; } }
    int t=(a.op>>9)-8,n=a.op&511; if(t<2){ aviso("accion",t,n); return; }
    if(n<80||t<32) switch(n){
    case 1: { OB; int x,y,d,c; if(posicion(poss[a.idx],x,y,d,c)){ repite(a); M.pon(o,x,y); } return; } case 2: { OB; M.pon(o,evEnt(a.e),o->y); return; } case 3: { OB; M.pon(o,o->x,evEnt(a.e)); return; }
    case 14: { OB; int x,y,d,c; if(posicion(poss[a.idx],x,y,d,c)){ int dx=x-o->x,dy=y-o->y; if(dx||dy) M.dirige(o,(int)lround(atan2(-(double)dy,dx)*16/3.14159265358979)&31); } return; }
    case 6: return; case 15: { OB; o->parada=true; return; } case 16: { OB; o->parada=false; return; } case 17: { OB; if(t==2){ int v=a.e?evEnt(a.e):a.idx; if(v<0) return; o->fAn=v+1; M.anima(o,false); o->cambio=true; } return; }
    case 18: { OB; o->fDir=(evEnt(a.e)&31)+1; M.anima(o,false); return; } case 19: { OB; o->fVel=std::max(0,std::min(100,evEnt(a.e)))+1; M.anima(o,false); return; } case 23: { OB; M.dirige(o,a.e?evEnt(a.e):M.dirAzar((uint32_t)a.idx)); return; }
    case 24: { OB; M.destruye(o); return; } case 26: { OB; o->vis=false; o->flash=0; return; } case 27: { OB; o->vis=true; o->flash=0; return; } case 28: { OB; o->flash=o->flashC=std::max(1,(int)a.idx); return; }
    case 31: { OB; Num v=evExp(a.e); if((unsigned)a.idx<NVAL) o->val[a.idx]=v; return; } case 32: { OB; Num v=evExp(a.e); if((unsigned)a.idx<NVAL) o->val[a.idx]=opera(2,o->val[a.idx],v); return; } case 33: { OB; Num v=evExp(a.e); if((unsigned)a.idx<NVAL) o->val[a.idx]=opera(4,o->val[a.idx],v); return; }
    case 34: { OB; if(rondaN==0) a.est=evEnt(a.e); else a.est++; if((unsigned)a.idx<NVAL) o->val[a.idx]=Num((int)a.est); return; }
    case 35: { OB; int b=evEnt(a.e); if((unsigned)b<32) o->fl|=1u<<b; return; } case 36: { OB; int b=evEnt(a.e); if((unsigned)b<32) o->fl&=~(1u<<b); return; }
    case 38: { OB; o->tinta=a.idx&0xfff; o->fxn=0; return; } case 39: { OB; int v=std::max(0,std::min(128,evEnt(a.e))); uint32_t f=v==128?0:255-2*v; o->filtro=(o->filtro&0xffffff)|f<<24; o->conFiltro=true; return; }
    case 40: { OB; int v=std::max(0,evEnt(a.e)); if(o->pd&&v>=(int)o->pd->img.size()) v=(int)o->pd->img.size()-1; if(v<0) v=0; o->fCua=v+1; M.anima(o,false); return; }
    case 49: { OB; U16 s=aTxt(evExp(a.e)); if((unsigned)a.idx<NTXT){ if(o->str.size()<=(size_t)a.idx) o->str.resize(a.idx+1); o->str[a.idx]=std::move(s); } return; }
    case 50: { OB; o->fNombre=aTxt(evExp(a.e)); o->txtCambia=true; return; } case 51: { OB; int v=evEnt(a.e); if(v>0&&v!=puntos(o)){ int de=puntos(o); if(evEnt(a.e2)&&de>0){ o->tw=o->tw*v/de; o->th=o->th*v/de; } o->alto=v; o->txtCambia=true; } return; } case 56: { OB; if(o->color!=(uint32_t)a.idx){ o->color=(uint32_t)a.idx; o->txtCambia=true; } return; }
    case 57: { OB; if(o->inf->oe&0x200){ M.zQuita(o); M.zPon(o,true); } return; } case 58: { OB; if(o->inf->oe&0x200){ M.zQuita(o); M.zPon(o,false); } return; }
    case 59: { OB; Obj* b=siguiente(a.ol2,false); if(b&&(b->inf->oe&0x200)) M.zDetras(o,b); return; } case 60: { OB; Obj* b=siguiente(a.ol2,false); if(b&&(b->inf->oe&0x200)) M.zDelante(o,b); return; } case 61: { OB; M.capaDe(o,evEnt(a.e)-1); return; }
    case 63: { OB; std::string s=utf8(aTxt(a.e->v)); o->fxn=0; o->tinta=0; for(char& c:s) c=(char)tolower(c); if(s=="add") o->tinta=9; else if(s=="invert") o->tinta=2; else if(!s.empty()){ o->fxn=fxDe(s); o->fxp[0]=o->fxp[1]=0; } return; }
    case 64: { OB; Num v=evExp(a.e2); std::string s=utf8(aTxt(evExp(a.e))); for(char& c:s) c=(char)tolower(c); o->fxp[s=="foffset"||s=="fbase"?1:0]=(float)aDob(v); return; } case 65: { OB; o->filtro=(o->filtro&0xffffff)|(uint32_t)(255-std::max(0,std::min(255,evEnt(a.e))))<<24; o->conFiltro=true; return; }
    case 66: { OB; uint32_t v=(uint32_t)evEnt(a.e); o->filtro=(o->filtro&0xff000000)|(v&255)<<16|(v&0xff00)|(v>>16&255); o->conFiltro=true; return; }
    case 80: if(t==7){ OB; ponCont(o,evExp(a.e)); return; } else if(t==2){ OB; dibPega(o); return; } break;
    case 81: if(t==7){ OB; ponCont(o,opera(2,o->cnt,evExp(a.e))); return; } break; case 82: if(t==7){ OB; ponCont(o,opera(4,o->cnt,evExp(a.e))); return; } break;
    case 84: if(t==3){ OB; int v=a.e?evEnt(a.e)-1:a.idx; U16 s=parrafo(o,v); o->parr=std::max(0,v); if(s!=o->txt){ o->txt=std::move(s); o->txtCambia=true; } return; } break; case 88: if(t==3){ OB; const Num v=evExp(a.e); if(aTxt(v)!=o->txt){ U16 s=aTxt(v); o->txt=std::move(s); o->txtCambia=true; } return; }
        { OB; double g=fmod(aDob(evExp(a.e)),360.0); if(g<0) g+=360; if((float)g!=o->ang){ o->ang=(float)g; M.mide(o); o->cambio=true; } return; }
    case 85: case 86: case 87: { OB; float v=(float)aDob(evExp(a.e)); if(v<0) v=0; if(n!=87&&o->ex!=v){ o->ex=v; o->cambio=true; } if(n!=86&&o->ey!=v){ o->ey=v; o->cambio=true; } if(o->cambio) M.mide(o); return; } }
    if(t>=32){ OB; const Ex* p[3]={a.e,a.e2,a.e3}; extAcc(t,n,o,p,a.np); return; } aviso("accion",t,n); }
static void corre(Grupo& g){ if(g.una){ int32_t ant=g.guardada; g.guardada=(int32_t)M.vuelta; if(ant==(int32_t)M.vuelta||ant==(int32_t)M.vuelta-1) return; }
    dondeVa=2; accN++; rondaN=0; repetir=0; enAcc=true; Accion* a=&accs[g.a0]; Accion* f=a+g.na; for(Accion* k=a;k<f;k++){ k->rep=0; ejecuta(*k); } while(repetir){ rondaN++; repetir=0; for(Accion* k=a;k<f;k++) if(k->rep){ k->rep=0; ejecuta(*k); } } enAcc=false; }
static void ejecutaGrupo(int gi,Obj* o,int dato,Obj* otro,bool disp){ Grupo& g=grupos[gi]; if(g.apagado) return; Cond* c=&conds[g.c0]; Cond* f=c+g.nc; enOr=false; orVacio=false;
    if(!g.conO){ evN++; if(disp){ if(!dispara(*c,gi,o,dato,otro)) return; c++; } for(;c<f;c++) if(!evalua(*c,g)) return; corre(g); return; }
    marcaN++; bool alguna=false; static std::vector<Lista*> marcadas; marcadas.clear(); enOr=true;
    while(c<f){ evN++; orVacio=false; tocadas.clear(); if(disp){ if(!dispara(*c,gi,o,dato,otro)) orVacio=true; c++; } for(;c<f&&c->op!=OPC(-1,24);c++) if(!evalua(*c,g)) orVacio=true; if(c<f) c++;
        for(Lista* l:tocadas){ if(l->marca!=marcaN){ l->marca=marcaN; marcadas.push_back(l); for(Obj* k=l->prim;k;k=k->sig) k->marca&=~1; } for(Obj* k=l->sel;k;k=k->sel) k->marca|=1; } if(!orVacio) alguna=true; }
    orVacio=false; enOr=false; if(!alguna) return; evN++; for(Lista* l:marcadas){ l->ev=evN; Obj** u=&l->sel; for(Obj* k=l->prim;k;k=k->sig) if(k->marca&1){ *u=k; u=&k->sel; } *u=nullptr; } corre(g); }
void evDispara(const std::vector<int>& L,Obj* o,int dato,Obj* otro){ for(size_t i=0;i<L.size();i++) ejecutaGrupo(L[i],o,dato,otro,true); }
void evInicio(){ for(int g:lInicio) ejecutaGrupo(g,nullptr,0,nullptr,true); }
void evFin(){ for(int g:lFin) ejecutaGrupo(g,nullptr,0,nullptr,true); }
void evTic(){ if(nTemp>4096){ temp.resize(256); } nTemp=0; if(M.ent.alguna) for(int g:lTecla) ejecutaGrupo(g,nullptr,0,nullptr,true); if(M.primera) evInicio(); const int* g=lSiempre.data(); for(size_t i=0,n=lSiempre.size();i<n;i++){ if(i+4<n){ __builtin_prefetch(&grupos[g[i+4]]); __builtin_prefetch(&conds[grupos[g[i+2]].c0]); } dondeVa=2; if(!grupos[g[i]].apagado) ejecutaGrupo(g[i],nullptr,0,nullptr,false); } }
// Perfilador por muestreo: otro nucleo mira 'dondeVa' cada 0,5 ms (en la consola no hay gprof)
volatile uint32_t dondeVa=0; static std::unordered_map<uint32_t,uint32_t> muestras; static uint32_t nMues=0; static volatile bool sacando=false; static bool perfilando=false;
static void muestrea(){ for(;;){ plat::duermeUs(500); if(sacando) continue; uint32_t d=dondeVa; if(muestras.size()<400||muestras.count(d)) muestras[d]++; nMues++; } }
void evPerfilInicia(){ perfilando=true; muestras.reserve(512); plat::hilo(muestrea,2); }
void evPerfilSaca(){ if(!perfilando||!nMues) return; sacando=true; plat::duermeUs(2000); std::vector<std::pair<uint32_t,uint32_t>> v; for(auto& m:muestras) v.push_back({m.second,m.first}); std::sort(v.rbegin(),v.rend()); std::string s; for(size_t i=0;i<v.size()&&i<28;i++){ char b[60]; uint32_t k=v[i].second,o=k&0xffff; static const char* F[]={"fuera","objetos","grupos","limpieza","dibujo"}; if(k<5) snprintf(b,60,"%s %.1f%%, ",F[k],v[i].first*100./nMues); else snprintf(b,60,"%s %d:%s%d %.1f%%, ",k>>16==1?"cond":"acc",(int)(o>>9)-8,k>>16==1?"-":"",(int)(o&511),v[i].first*100./nMues); s+=b; } plat::registro("[perfil] %u muestras: %s\n",(unsigned)nMues,s.c_str()); muestras.clear(); nMues=0; sacando=false; }
void evPerfil(){ plat::registro("[eventos] textos temporales %d\n",(int)nTemp); }
