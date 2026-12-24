// Menu MODS (SELECT): letra, pantalla, suavizado, contador e ir a una escena. El juego se queda quieto mientras esta abierto. Se guarda en partidas/mods.ini.
#include "mods.h"
#include "recorrido.h"
#include "logros.h"
#include "plat.h"
#include <cstring>
Mods mods; static bool abierto=false; static int fila=0,escena=0; static bool ingles=false;
static const char* FU[]={"Original","Audiowide","Bitcount_Double","Handjet","Jersey_10","Jersey_15","Micro_5","Orbitron","Pixelify_Sans","Press_Start_2P","Quantico","Share_Tech_Mono","Silkscreen","Tiny5","VT323","Workbench"};
static const int NFU=16; enum { F_LETRA,F_PANT,F_SUAVE,F_FPS,F_GAT,F_LOG,F_ESC,F_N };
static void aplica(){ dibLetraMods(mods.fuente?plat::recurso((std::string("fuentes/")+FU[mods.fuente]+".ttf").c_str()):""); }
void modsInicia(){ if(FILE* f=fopen(plat::partida("mods.ini").c_str(),"rb")){ char l[80]; int v; while(fgets(l,80,f)){ if(sscanf(l,"font=%d",&v)==1&&v>=0&&v<NFU) mods.fuente=v; if(sscanf(l,"screen=%d",&v)==1&&v>=0&&v<3) mods.pantalla=v; if(sscanf(l,"smooth=%d",&v)==1) mods.suave=v!=0; if(sscanf(l,"fps=%d",&v)==1) mods.fps=v!=0; if(sscanf(l,"triggers=%d",&v)==1&&v>=0&&v<4) mods.gatillos=v; } fclose(f); } aplica(); plat::ponTactil(mods.gatillos); logrosInicia(); }
static void guarda(){ if(FILE* f=fopen(plat::partida("mods.ini").c_str(),"wb")){ fprintf(f,"font=%d\nscreen=%d\nsmooth=%d\nfps=%d\ntriggers=%d\n",mods.fuente,mods.pantalla,mods.suave,mods.fps,mods.gatillos); fclose(f); } }
bool modsAbierto(){ return abierto||logrosAbierto(); }
// Los logros tambien se abren desde los menus del juego: una opcion mas bajo "Exit" en el de empezar (escena 5) y triangulo en la pausa
static bool cuarta=false; static Obj* primero(int oi){ auto i=M.deOi.find(oi); return i!=M.deOi.end()&&i->second<(int)M.listas.size()?M.listas[i->second]->prim:nullptr; }
static Obj* enElegir(){ if(M.nCuadro!=5||primero(288)) return nullptr; Obj* v=primero(286); return v&&aEnt(v->val[0])==0?v:nullptr; } static bool enPausa(){ return M.nCuadro>=6&&primero(240); }
static bool traga=false; bool modsTraga(uint32_t b){ if(cuarta) traga=true; else if(!b) traga=false; return traga; }   // el juego no ve los botones de esos menus hasta soltarlos
 void modsTras(){ logrosPasa(); if(cuarta) if(Obj* c=primero(287)) c->y=324; }
void modsIrA(int escena){ M.sigCuadro=escena; if(escena>=7){ /* como hace el mapa: la fase empieza por el principio, no donde estaba la partida */ auto T=[](size_t i,const char16_t* v){ if(i<M.globS.size()) M.globS[i]=U16(v); }; T(0,u""); T(1,u""); T(2,u""); T(3,u""); T(6,u"0"); T(11,u""); for(size_t i:{24,19,20}) if(i<M.glob.size()) M.glob[i]=Num(0); } }
bool modsPaso(uint32_t p){ if(logrosAbierto()){ logrosPaso(p); if(!logrosAbierto()&&!abierto){ sonPausaTodo(false); traga=true; } return true; }
    if(!abierto){ Obj* v=enElegir(); if(!v) cuarta=false; else if(!cuarta&&(p&plat::ABA)&&aEnt(v->val[1])==2) cuarta=true; else if(cuarta&&(p&plat::ARR)) cuarta=false; if((cuarta&&(p&plat::CRUZ))||((p&plat::TRI)&&enPausa())){ logrosAbre(); sonPausaTodo(true); return true; }
        if(p&plat::SELECT){ abierto=true; escena=M.nCuadro; ingles=!plat::espanol(); sonPausaTodo(true); return true; } return false; }
    if(p&(plat::SELECT|plat::CIRC)){ abierto=false; guarda(); sonPausaTodo(false); return true; } if(p&plat::ARR) fila=(fila+F_N-1)%F_N; if(p&plat::ABA) fila=(fila+1)%F_N; int d=p&plat::DER?1:p&plat::IZQ?-1:0; bool x=p&plat::CRUZ; if(x&&fila!=F_ESC) d=1;
    if(d) switch(fila){ case F_LETRA: mods.fuente=(mods.fuente+NFU+d)%NFU; aplica(); break; case F_PANT: mods.pantalla=(mods.pantalla+3+d)%3; break; case F_SUAVE: mods.suave=!mods.suave; break; case F_FPS: mods.fps=!mods.fps; break; case F_GAT: mods.gatillos=(mods.gatillos+4+d)%4; plat::ponTactil(mods.gatillos); break; case F_LOG: if(x) logrosAbre(); break; case F_ESC: escena=(escena+M.ccn.nCuadros-1+d)%(M.ccn.nCuadros-1); /* el ultimo cuadro esta vacio */ break; }
    if(x&&fila==F_ESC&&M.nCuadro>=6){ modsIrA(escena);
        abierto=false; guarda(); sonPausaTodo(false); } return true; }
void modsDibuja(double fps,double ms){ if(mods.fps&&!abierto){ char b[60]; snprintf(b,60,"%.0f fps  %.1f ms",fps,ms); dibLetrero(6,522,16,b,0xffffff); } if(logrosAbierto()){ logrosDibuja(); logrosAviso(); return; }
    if(!abierto){ bool en=!plat::espanol(); if(enElegir()) dibTitulo(120+254*1.1333f,318*1.1333f,19,en?"Achievements":"Logros",0xffffff); else if(enPausa()) dibTitulo(120+114*1.1333f,451*1.1333f,18,en?"\xe2\x96\xb3 Achievements":"\xe2\x96\xb3 Logros",0xffd020); logrosAviso(); return; }
    dibCaja(0,0,960,544,0x80000000); dibMarco(170,70,620,404); dibTitulo(206,88,32,"MODS",0x40c8ff);
    static const char* T[2][F_N]={{"Letra","Pantalla","Suavizado","Contador de fps","L2 y R2","Logros","Ir a la escena"},{"Font","Screen","Smoothing","FPS counter","L2 and R2","Achievements","Go to scene"}}; static const char* P[2][3]={{"4:3 entera","Pixel exacto","Estirada"},{"4:3 full","Exact pixels","Stretched"}}; static const char* G[2][4]={{"apagados","Panel trasero, arriba","Panel trasero entero","Pantalla"},{"off","Rear pad, top","Whole rear pad","Touchscreen"}}; const char* SN[2][2]={{"no","s\xc3\xad"},{"off","on"}};
    for(int i=0;i<F_N;i++){ std::string v; switch(i){ case F_LETRA: v=FU[mods.fuente]; for(char& c:v) if(c=='_') c=' '; break; case F_PANT: v=P[ingles][mods.pantalla]; break; case F_SUAVE: v=SN[ingles][mods.suave]; break; case F_FPS: v=SN[ingles][mods.fps]; break; case F_GAT: v=G[ingles][mods.gatillos]; break; case F_LOG: v=std::to_string(logrosHechos())+" / "+std::to_string(logrosTotal()); break; default: { char b[90]; snprintf(b,90,"%d %s",escena,M.ccn.nombreCuadro(escena).c_str()); v=M.nCuadro>=6?b:ingles?"load a game first":"carga antes una partida"; } } uint32_t c=i==fila?0x40c8ff:0xe8e8e8; int y=140+i*39; if(i==fila){ dibCaja(192,(float)y-7,576,36,0xffe8c050); dibCaja(194,(float)y-5,572,32,0xff28587c); } dibLetrero(210,(float)y,22,T[ingles][i],c); dibLetrero(480,(float)y,22,(i==F_LOG?v:"< "+v+" >").c_str(),c); }
    logrosAviso(); dibLetrero(210,430,18,ingles?"Left/Right: change   Cross: accept   Circle: close":"Izq./Der.: cambiar   Equis: aceptar   C\xc3\xadrculo: cerrar",0xb0b0b0); }
