#include "recorrido.h"
#include "plat.h"
#include <algorithm>
void extMarca(int oi,int linea,const char* k);
struct Sala { int e,c,f,x,y; std::string n; };
static std::vector<Sala> salas; static size_t cur=0; static int nm=120,desde=0,est=0,espera=0,medidos=0,perdidos=0; static bool otro=false,cont=false,limpia=false,fotos=false,rap=false,esWarp=false,activo=false; static double carga=0,suma=0,peor=0; static std::vector<std::string> pedidas;
static std::string nombreSala(int e,int c,int f){ char b[40]; snprintf(b,40,"%d-%d.%d",e,c,f); return b; }
void ponJugador(int x,int y){ for(auto* l:M.listas) if((l->oi==41||l->oi==46||l->oi==44||l->oi==40)&&l->prim){ l->prim->x=x; l->prim->y=y; l->prim->cambio=true; l->cajasV=false; if(l->oi==41){ l->prim->val[23]=Num(x); l->prim->val[24]=Num(y); } } }
// Salas de la escena cargada: pantallas con un suelo firme y sitio libre encima; se guarda el punto mas centrado
static void busca(int e,std::vector<Sala>& r){ const int P=16; int W=M.cu.w/P,H=M.cu.h/P; std::vector<uint8_t> s((size_t)W*H); for(auto& f:M.fondos) if(f.obst==1) for(int y=std::max(0,(f.y+P/2)/P);y<std::min(H,(f.y+f.h+P/2)/P);y++) for(int x=std::max(0,(f.x+P/2)/P);x<std::min(W,(f.x+f.w+P/2)/P);x++) s[(size_t)y*W+x]=1;
    for(int f=0;f<M.cu.h/480;f++) for(int c=0;c<M.cu.w/640;c++){ int mejor=1<<30,bx=0,by=0; for(int y=f*30+6;y<f*30+30&&y<H;y++) for(int x=c*40+2;x<c*40+36;x++){ if(!s[(size_t)y*W+x]||!s[(size_t)y*W+x+1]) continue; bool libre=true; for(int k=1;k<=6&&libre;k++) for(int i=-1;i<=2;i++) if(s[(size_t)(y-k)*W+x+i]) libre=false; if(!libre) continue; int d=abs(x-c*40-20)+abs(y-f*30-20); if(d<mejor){ mejor=d; bx=x*P+16; by=y*P-48; } } if(mejor<1<<30) r.push_back({e,c,f,bx,by,nombreSala(e,c,f)}); } }
void recListado(){ for(int e=7;e<=16;e++) if(M.entra(e)){ std::vector<Sala> r; busca(e,r); for(auto& s:r) plat::registro("[sala] %s %d %d\n",s.n.c_str(),s.x,s.y); } }
static void lee(const std::string& ruta,bool w){ FILE* f=fopen(ruta.c_str(),"rb"); if(!f) return; char b[200]; while(fscanf(f,"%199s",b)==1){ std::string s=b; if(s=="FRAMES"){ if(fscanf(f,"%d",&nm)!=1) nm=120; } else if(s=="DESDE"){ if(fscanf(f,"%d",&desde)!=1) desde=0; } else if(s=="LIMPIA") limpia=true; else if(s=="FOTOS") fotos=true;  else pedidas.push_back(s); } fclose(f); if(w) esWarp=true; }
void recInicia(const std::string& tour,const std::string& warp,bool r){ rap=r; lee(tour,false); if(pedidas.empty()) lee(warp,true); activo=!pedidas.empty(); if(activo) plat::registro("[recorrido] pedido: %d entradas, %d cuadros por sala; empieza al entrar en la partida\n",(int)pedidas.size(),nm); }
// Entradas: "todas", una escena ("9") o una sala ("9-4.0"). El punto se busca al cargar la escena, asi que la lista se completa por escenas
static void lista(){ int volver=M.nCuadro; (void)volver; for(auto& p:pedidas){ int e,c,f; if(p=="todas") for(int i=7;i<=16;i++) salas.push_back({i,-1,-1,0,0,""}); else if(sscanf(p.c_str(),"%d-%d.%d",&e,&c,&f)==3) salas.push_back({e,c,f,-1,-1,nombreSala(e,c,f)}); else if(sscanf(p.c_str(),"%d",&e)==1) salas.push_back({e,-1,-1,0,0,""}); } }
static bool habla(){ for(auto* l:M.listas) if(l->oi==173&&l->prim) return true; return false; }
static bool jugador(){ for(auto* l:M.listas) if(l->oi==41&&l->prim) return true; return false; }
// Como "Continuar": $6=1 hace que el juego se salte las introducciones que sujetan al jugador
// La escena 9 va primero asi (la moto no suelta al jugador); las demas entran por el principio y dejan "Continuar" para el segundo intento
static void salta(int e){ sonParaTodo();   /* al saltar a mitad de una pelea quedaban sus bucles sonando y se acumulaban */
    modsIrA(e); cont=(e==9)!=otro; if(M.globS.size()>6&&cont) M.globS[6]=u"1"; }
static void falla(const char* que){ if(!otro){ otro=true; est=1; return; } otro=false;   // segundo intento con el otro modo de entrada
    plat::registro("[recorrido] %d/%d sala %s: FALLA %s\n",(int)cur+1,(int)salas.size(),salas[cur].n.c_str(),que); cur++; est=1; }
uint32_t recPaso(){ if(!activo) return 0; uint32_t ex=0; static uint32_t t=0; t++;
    if(est==0){ if(M.nCuadro<6){ espera=0; return 0; } if(++espera<120) return 0; lista(); est=1; }
    for(auto* l:M.listas){ if(l->oi==173&&l->prim&&t%40<4) ex|=plat::START; if(l->oi==50&&l->prim) l->prim->cnt=Num(100); }   // salta dialogos y no deja morir
    if(est==1){ if(cur>=salas.size()){ plat::registro("[recorrido] fin\n"); est=9; return 0; } Sala& s=salas[cur]; if(s.n.empty()||limpia||otro||M.nCuadro!=s.e||!jugador()){ salta(s.e); est=2; } else est=3; espera=0; carga=0; return 0; }
    if(est==2&&M.nCuadro==salas[cur].e&&M.vuelta>=1&&jugador()){ if(M.nCuadro==10) extMarca(164,415,"415"); if(M.nCuadro==14) extMarca(164,263,"s93"); /* equipo de buceo: sin el, la escena 10 ahoga al jugador; s93 = cartel "5 hours earlier" ya visto */ Sala& q=salas[cur]; if(!q.n.empty()&&q.x<0){ std::vector<Sala> r; busca(q.e,r); for(auto& k:r) if(k.n==q.n){ q.x=k.x; q.y=k.y; } } if(q.x>0&&cont) ponJugador(q.x,q.y); }
    if(est==2){ if(M.nCuadro!=salas[cur].e||M.vuelta<30||!jugador()||(!cont&&M.vuelta<900&&(M.vuelta<90||habla()))){ if(++espera>1500) falla("no termino de cargar"); return ex; } espera=0; est=3;
        std::vector<Sala> r; busca(M.nCuadro,r); if(salas[cur].n.empty()){ salas.erase(salas.begin()+cur); salas.insert(salas.begin()+cur,r.begin(),r.end()); if(desde){ cur=std::min(salas.size(),(size_t)desde); desde=0; est=1; return 0; } if(cur>=salas.size()||r.empty()){ est=1; return 0; } }
        for(auto& q:salas) for(auto& k:r) if(q.n==k.n){ q.x=k.x; q.y=k.y; } }
    if(est==3){ Sala& s=salas[cur]; if(s.x<0){ if(limpia||s.x==-2) falla("sin suelo donde poner al jugador"); else { s.x=-2; salta(s.e); est=2; } return ex; } if(espera==0) plat::registro("[recorrido] entra %d/%d sala %s (%d,%d)\n",(int)cur+1,(int)salas.size(),s.n.c_str(),s.x,s.y); ponJugador(s.x,s.y); if(++espera>=45){ est=4; espera=0; medidos=perdidos=0; suma=peor=0; if(esWarp){ activo=false; plat::registro("[recorrido] warp hecho\n"); } } return ex; }
    if(est==4&&(M.nCuadro!=salas[cur].e||!jugador())){ char b[80]; snprintf(b,80,"sale sola a la escena %d",M.nCuadro); falla(b); }
    return ex; }
bool recCuadro(double dt,std::string& foto){ if(!activo) return false; if(est==9) return true; if(est==2||est==3) carga=std::max(carga,dt*1000); if(est!=4) return false; if(++espera<=10) return false;
    medidos++; suma+=dt*1000; peor=std::max(peor,dt*1000); if(dt>.025) perdidos++; if(medidos<nm) return false;
    { Sala& s=salas[cur]; int px=-9999,py=0; for(auto* l:M.listas) if(l->oi==41&&l->prim){ px=l->prim->x; py=l->prim->y; } if(px<M.sx-32||px>M.sx+672||py<M.sy-32||py>M.sy+512||abs(px-s.x)>640||abs(py-s.y)>960){ if(fotos) foto=s.n; char b[120]; snprintf(b,120,"el jugador no esta donde se puso: (%d,%d), camara (%d,%d)",px,py,M.sx,M.sy); falla(b); return false; } }
    double med=suma/medidos,fps=std::min(rap?60.:1e9,1000/med); bool lenta=fps<55;   /* objetivo: 55 a 60 */ Sala& s=salas[cur]; plat::registro("[recorrido] %d/%d sala %s: carga %.0f ms, %.1f fps, media %.2f ms, peor %.2f ms, %d frames perdidos (>25 ms) [%s]\n",(int)cur+1,(int)salas.size(),s.n.c_str(),carga,fps,med,peor,perdidos,lenta?"lenta: ver [ritmo]":"ok"); if(fotos) foto=s.n; otro=false; cur++; est=1; return false; }
