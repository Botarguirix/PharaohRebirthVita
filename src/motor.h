// Motor: objetos, animaciones, capas, choques y eventos de Fusion 2, leidos del juego original.
#pragma once
#include "ccn.h"
#include <cmath>
struct Num { int t=0; union{ int32_t i; double d; const U16* s; }; Num():d(0){} Num(int v):d(0){ i=v; } Num(double v):t(2){ d=v; } Num(const U16* v):t(1),d(0){ s=v; } };   // 0 entero, 1 texto, 2 decimal
static inline int aEnt(const Num& n){ if(n.t==0) return n.i; if(n.t==2){ if(!(n.d>-2147483649.0&&n.d<2147483648.0)) return INT32_MIN; return (int)n.d; } return 0; }
static inline double aDob(const Num& n){ return n.t==2?n.d:n.t==0?(double)n.i:0; }
extern const U16 vacio; static inline const U16& aTxt(const Num& n){ return n.t==1&&n.s?*n.s:vacio; }
enum { NVAL=26, NTXT=10 };
struct Obj; struct Ext;
struct Caja { int x,y,x1,y1; Obj* o; };
// Lista y Obj: lo que tocan las condiciones va junto en las primeras lineas de cache (32 bytes en la consola)
struct alignas(32) Lista { int oi=-1,tipo=0; Obj* prim=nullptr; int n=0; uint32_t ev=0; Obj* sel=nullptr; int nsel=0; uint32_t marca=0;       // seleccion en condiciones
    uint32_t acc=0,vuelta=0; uint8_t modo=0; bool mas=false; Obj *cur=nullptr,*sig=nullptr;                                          // recorrido en acciones
    std::vector<int> finAnim,choque,choqueFondo; bool choca=false; uint16_t lim=0; std::vector<int> enCual; std::vector<Caja> cajas; bool cajasV=false; };   // cajas: rectangulos de sus objetos; cajasV se quita si algo se mueve, cambia de tamano, nace o muere   // lim: en que choques participa (0x100 objetos, 0x200 fondo, 0x400 salir del nivel)
struct Cual { int id=0,tipo=0; std::vector<Lista*> L,V; bool viejo=true; /* V: las que tienen objetos, en el mismo orden */ uint32_t acc=0,vuelta=0; uint8_t modo=0; bool mas=false,tocada=false; size_t pos=0; Obj *cur=nullptr,*sig=nullptr; };
struct alignas(32) Obj {
    Obj *sig=nullptr,*sel=nullptr; uint32_t fl=0; int x=0,y=0; uint8_t marca=0; bool destr=false,muere=false,duerme=false,cambio=false,vis=true; Lista* li=nullptr;
    int w=0,h=0,hx=0,hy=0,img=-1,capa=0,an=-1,ncua=0;
    Num val[NVAL]; std::vector<U16> str;
    int num=0,oi=0,tipo=0; uint32_t id=0; InfoObj* inf=nullptr; Obj* ant=nullptr;
    Obj *zAtras=nullptr,*zDel=nullptr;                       // orden de dibujo dentro de la capa
    int fAn=0,fDir=0,fVel=0,fCua=0; bool parada=false; Anim* pa=nullptr; int dirA=-1,dirPrev=-1; AnimDir* pd=nullptr; int velC=-1,vmin=0,vmax=0,vdif=0,cont=0,vel=0,rep=0,vuelta=0,cua=0,dir=0;
    float ang=0,ex=1,ey=1;
    uint32_t tinta=0,filtro=0xffffffff; bool conFiltro=false; int fxn=0; float fxp[2]={0,0};   // filtro = A R G B
    int flash=0,flashC=0;
    Num cnt; double cmin=-2147483648.0,cmax=2147483647.0; U16 txt; int parr=0,fuente=0,alto=0; U16 fNombre; uint32_t color=0; int tw=0,th=0; bool txtCambia=true; void* txtDib=nullptr;
    struct { int x=0,y=0,w=0,h=0,img=-1,capa=0; float ang=0,ex=0,ey=0; bool plat=false,r=false; } uf;   // ultimo choque con el fondo: vale mientras no cambie nada de esto (los muros de una escena no cambian)
    std::vector<uint32_t> chAhora,chAntes; int chVuelta=-1; Ext* ext=nullptr;
    int izq() const { return x-hx; } int arr() const { return y-hy; } };
struct CapaV { uint32_t flags; float cx,cy; bool vis; int dx=0,dy=0; Obj *atras=nullptr,*del=nullptr; int fxn=0; uint32_t filtro=0xffffffff; float fxp[2]={0,0}; };
struct Fondo { int img,x,y,w,h,obst,colis,capa; bool mosaico; uint32_t tinta,filtro; int fxn=0; float fxp[2]={0,0}; float ang=0,ex=1,ey=1; bool pegado=false; };
struct Filas { int w=0,h=0,paso=0; bool llena=false; /* sin huecos */ std::vector<uint32_t> b; bool en(int x,int y) const { return (unsigned)x<(unsigned)w&&(unsigned)y<(unsigned)h&&(b[(size_t)y*paso+(x>>5)]>>(x&31)&1); } uint32_t trozo(int x,int y) const; };   // silueta para choques: 1 bit por pixel
struct Entrada { uint8_t tecla[256]={}; uint32_t pulsada[256]={}; bool alguna=false; int joyX=32767,joyY=32767,pov=65535; uint32_t bot=0; };
struct Motor {
    CCN ccn; std::string dirDatos; Cuadro cu; int nCuadro=0,sigCuadro=-1; bool fin=false; uint32_t tic=0; int dtms=16; uint32_t ms=0; uint32_t vuelta=0; uint16_t semilla=1; bool primera=true;
    std::vector<Obj*> hueco; int nObj=0; uint32_t cid=0; std::vector<Obj*> libres,matar; std::vector<Lista*> listas; std::unordered_map<int,int> deOi; std::vector<Cual> cuales; std::vector<CapaV> capas; std::vector<Fondo> fondos;
    std::vector<std::vector<int>> fondosCapa; int sx=0,sy=0,psx=0,psy=0; bool pend=false; int z[8]; Entrada ent; std::vector<Num> glob; std::vector<U16> globS;
    struct Guardado { std::vector<Num> val; std::vector<U16> str; uint32_t fl=0; Num cnt; double mi=0,ma=0; U16 txt; int parr=0; }; std::unordered_map<int,std::vector<Guardado>> persiste;
    int ventW=640,ventH=480;
    bool abrir(const std::string& dir); bool entra(int n); void sale(); bool paso();
    Obj* crea(int oi,const Inst* in,int x,int y,int dir,int capa,bool ini); void destruye(Obj* o); void quita(Obj* o); void anima(Obj* o,bool avanza); void mide(Obj* o); void pon(Obj* o,int x,int y); void dirige(Obj* o,int d); void manejaObj(Obj* o); void trasMover(Obj* o);
    bool visible(const Obj* o) const { return o->vis&&capas[o->capa].vis; }
    void zPon(Obj* o,bool delante); void zQuita(Obj* o); void zDetras(Obj* o,Obj* de); void zDelante(Obj* o,Obj* de); void capaDe(Obj* o,int c);
    bool choca(Obj* a,Obj* b); bool chocaFondo(Obj* o,bool plat); const Filas& silueta(int img); void centra(int x,int y,int que); void aplicaScroll(); void puntoAccion(const Obj* o,int& x,int& y); int azar(int n); int dirAzar(uint32_t m); void ordenaZ();
    int objs(int ol) const; };
extern Motor M;
extern volatile uint32_t dondeVa;   // que hace la logica ahora mismo; lo mira el perfilador (--perfil). 1 objetos, 2 grupos, 3 pantalla y limpieza, 4 dibujo, 1<<16|op condicion, 2<<16|op accion
void evPerfilInicia(); void evPerfilSaca();
// eventos.cpp
struct Ex; struct Cond; struct Accion; struct Grupo;
void evCompila(); void evTic(); void evInicio(); void evFin(); void evDispara(const std::vector<int>& L,Obj* o,int dato,Obj* otro); size_t evMemoria();
Num evExp(const Ex* e); int evEnt(const Ex* e); const U16* evTexto(U16&& s); void evPerfil();
Obj* evSiguiente(int ol); bool evSoloUno(int ol,double (*v)(Obj*,int),int idx,bool mayor);
// ext.cpp
struct Ext { int tipo=0; virtual ~Ext(){} };
struct ExtOnda : Ext { int modo=0,dir=0,amp=0,des=0,ondas=1; }; struct ExtFoto : Ext { bool cargada=false; int px=640,py=480; };   // Perspective y Active Picture
void extCrea(Obj* o); bool extCond(int tipo,int n,Obj* o,const Ex* const* p,int np,int ol2); void extAcc(int tipo,int n,Obj* o,const Ex* const* p,int np); Num extExp(int tipo,int n,Obj* o,const Num* a);
int extAridad(int tipo,int n); double selValor(Obj* o,int i); bool extCaptura(); std::string rutaLee(const U16& s); std::string rutaEscribe(const U16& s); int teclaDe(const std::string& s);
// son.cpp
void sonInicia(); void sonMudo(); void sonMudoPaso(); void sonToca(int h,int canal,int veces); void sonArchivo(const U16& f,int canal,int veces); void sonPara(int canal); void sonParaMuestra(int h); void sonParaTodo(); void sonPausa(int canal,bool p); void sonVol(int canal,int v); void sonVolMuestra(int h,int v); void sonVolGeneral(int v); void sonFrec(int canal,int f); void sonFrecMuestra(int h,int f); bool sonSuena(int h); bool sonCanal(int c); int sonPos(int c); int sonDur(int c); int sonVolDe(int h); void sonAjuste(float musica,float efectos); std::string sonEstado();
// dib.cpp
void dibInicia(); void dibCuadro(); void dibRemata(double fps,double ms); void dibEntra(); void dibSuelta(Obj* o); void dibPega(Obj* o); void dibCaptura(int w,int h); void dibCargaFuente(const std::string& ruta); std::string dibEstado(); int fxDe(const std::string& n); void dibFoto(const char* f);
