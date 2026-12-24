// Logros locales. El juego ya decide cuando se ganan: el objeto steam_icon lleva el numero y la extension Steamworks recibe el nombre (accion 102, ext.cpp).
// Aqui se guardan en partidas/logros.ini, se avisa en pantalla y se enseña la lista, con los marcos del propio juego.
// Nombres en ingles e iconos: los de Steam, de ux0:data/pharaorebirth/logros/ (tools/logros_steam.sh), leidos tal cual. Sin ellos, texto en español y hueco vacio.
#include "logros.h"
#include "mods.h"
#include "plat.h"
#include "jpg.h"
#include <atomic>
#include <cctype>
#include <cstring>
struct Logro { const char *id,*nom,*des; std::string en,enDes; bool hecho; };
static Logro L[]={
    {"welcome","Bienvenida","Empieza a jugar."},{"collection","Pieza de colección","Consigue una pieza de colección."},{"carrots","Zanahorias","Consigue las zanahorias."},{"wine","Vino","Consigue el vino."},{"noodle","Udon","Consigue el udon."},
    {"gun","Ametralladora","Consigue la ametralladora."},{"grenade","Granada","Consigue la granada."},{"claymore","Mina Claymore","Consigue la Claymore."},{"shabti","Shabti","Consigue el shabti."},{"soot","Hollín del horno","Consigue el hollín del horno."},
    {"cherub","Querubín","Consigue el querubín."},{"anubis","Anubis","Consigue a Anubis."},{"freefall","Maestro de la caída libre","Pasa el ascensor del hotel sin recibir daño."},{"car00","¡En marcha!","Pasa la fase del auto sin continuar."},{"car01","As del volante","Pasa la fase del auto en menos de 3:30."},
    {"stealth","Paso sigiloso","Adelanta a la ardilla."},{"aerial5","5 en el aire","Encadena 5 golpes en el aire."},{"aerial10","10 en el aire","Encadena 10 golpes en el aire."},{"aerial15","15 en el aire","Encadena 15 golpes en el aire."},{"aerial20","20 en el aire","Encadena 20 golpes en el aire."},
    {"aerial25","25 en el aire","Encadena 25 golpes en el aire."},{"aerial30","30 en el aire","Encadena 30 golpes en el aire."},{"fighter","Luchador","Rompe la puerta de Sehur I."},{"sniper","Francotirador","Empieza el modo francotirador con Andre."},{"collector","Coleccionista","Reúne todos los objetos."},
    {"clear","Juego terminado","Mira el final."},{"extraclear","Fase extra terminada","Mira el segundo final."},{"b-time","Rango B","Saca un rango B en el Boss Rush."},{"a-time","Rango A","Saca un rango A en el Boss Rush."},{"s-time","Rango S","Saca un rango S en el Boss Rush."}};
static const int N=sizeof L/sizeof *L,COL=10,CANDADO=N; static bool abierto=false,ver=false,ingles=false; static int sel=0; static std::vector<int> cola; static int queda=0;
static std::vector<uint8_t> hoja; static std::atomic<int> listos{0}; static bool subida=false; static std::string pend; static std::atomic<bool> guardando{false};
int logrosTotal(){ return N; } int logrosHechos(){ int n=0; for(auto& l:L) n+=l.hecho; return n; } bool logrosAbierto(){ return abierto; }
static bool lee(const std::string& r,std::vector<uint8_t>& b){ FILE* f=fopen(r.c_str(),"rb"); if(!f) return false; fseek(f,0,SEEK_END); long n=ftell(f); fseek(f,0,SEEK_SET); b.resize(n>0?n:0); bool ok=n>0&&fread(b.data(),1,b.size(),f)==b.size(); fclose(f); return ok; }
// Esquema de Steam (KeyValues binario): tipo, clave y valor; 0 abre grupo y 8 lo cierra
static std::string icono[N+1];
static void esquema(const std::vector<uint8_t>& b){ size_t p=0; std::vector<std::string> R; Logro* l=nullptr; auto cad=[&]{ std::string s; while(p<b.size()&&b[p]) s+=(char)b[p++]; p++; return s; };
    while(p<b.size()){ int t=b[p++]; if(t==8){ if(R.empty()) return; R.pop_back(); continue; } std::string k=cad(); if(t==0){ R.push_back(k); continue; } if(t==1){ std::string v=cad(); const std::string d=R.empty()?"":R.back(); if(k=="name"&&d!="display"){ l=nullptr; for(auto& x:L) if(v==x.id) l=&x; } else if(l&&k=="english"&&d=="name") l->en=v; else if(l&&k=="english"&&d=="desc") l->enDes=v; else if(l&&k=="icon") icono[l-L]=v; else if(k=="icon_gray") icono[CANDADO]=v; continue; } p+=t==7||t==10?8:4; } }
static std::string carpeta(){ std::string r=plat::guardado("logros/"); return r; }
static void prepara(){ std::vector<uint8_t> b; std::string c=carpeta(); int n=0; if(lee(c+"esquema.bin",b)){ esquema(b); hoja.assign(512*256*4,0); for(int i=0;i<=N;i++){ Jpg j; if(icono[i].empty()||icono[i].find('/')!=std::string::npos||!lee(c+icono[i],b)||!j.lee(b)||j.w!=64||j.h!=64) continue; for(int y=0;y<64;y++) memcpy(&hoja[((size_t)(i/8*64+y)*512+i%8*64)*4],&j.px[(size_t)y*256],256); n++; } }
    plat::registro(n>N?"[logros] %d de %d, %d iconos\n":"[logros] %d de %d, solo %d iconos: faltan archivos en logros/\n",logrosHechos(),N,n); listos=n?1:-1; }
void logrosInicia(){ ingles=!plat::espanol(); std::vector<uint8_t> b; if(lee(plat::partida("logros.ini"),b)){ std::string t(b.begin(),b.end()); for(auto& l:L) l.hecho=("\n"+t).find("\n"+std::string(l.id)+"=1")!=std::string::npos; } plat::hilo(prepara,2); }
// En otro hilo: escribir en la tarjeta paraba el juego ~100 ms. Si llega otro logro a la vez, lo recoge logrosPasa
static void escribe(){ std::string r=plat::partida("logros.ini"); if(FILE* f=fopen((r+".tmp").c_str(),"wb")){ bool ok=fwrite(pend.data(),1,pend.size(),f)==pend.size(); ok=fclose(f)==0&&ok; if(ok){ remove(r.c_str()); rename((r+".tmp").c_str(),r.c_str()); } } guardando=false; }
static bool sucio=false;
void logroGana(const std::string& nom,bool prueba){ std::string id; for(char c:nom){ if(c!='-'&&!isalnum((uint8_t)c)) break; id+=c; }   /* a "s-time" le sobra texto detras */ for(int i=0;i<N;i++) if(id==L[i].id){ if(prueba){ cola.push_back(i); return; } if(L[i].hecho) return; L[i].hecho=true; cola.push_back(i); sucio=true; plat::registro("[logros] conseguido: %s (%d de %d)\n",L[i].id,logrosHechos(),N); return; } plat::registro("[logros] desconocido: '%s'\n",id.c_str()); }
void logrosPasa(){ if(queda>0&&--queda==0) cola.erase(cola.begin()); if(queda==0&&!cola.empty()) queda=240; if(sucio&&!guardando){ sucio=false; pend.clear(); for(auto& l:L) if(l.hecho) pend+=std::string(l.id)+"=1\n"; guardando=true; plat::hilo(escribe,1); } }
void logrosAbre(){ abierto=true; ver=false; ingles=!plat::espanol(); }
bool logrosPaso(uint32_t p){ if(!abierto) return false; if(p&(plat::CIRC|plat::SELECT|plat::START)){ abierto=false; return true; } int a=sel; if(p&plat::IZQ) sel=sel%COL?sel-1:sel+COL-1; if(p&plat::DER) sel=sel%COL<COL-1?sel+1:sel-COL+1; if(p&plat::ARR) sel=(sel+N-COL)%N; if(p&plat::ABA) sel=(sel+COL)%N; if(sel!=a) ver=false; if(p&plat::CRUZ) ver=!ver; return true; }
static const std::string nombre(const Logro& l){ return ingles&&listos>0&&!l.en.empty()?l.en:l.nom; } static const std::string descr(const Logro& l){ return ingles&&listos>0&&!l.enDes.empty()?l.enDes:l.des; }
static void pinta(int k,float x,float y,float s,int alfa=255){ if(listos>0){ if(!subida){ dibIconos(hoja.data()); subida=true; std::vector<uint8_t>().swap(hoja); } dibIcono(k,x,y,s,alfa); } else dibCaja(x,y,s,s,k==CANDADO?0xff303030:0xff3c7850); }
void logrosDibuja(){ if(!abierto) return; char b[60]; dibCaja(0,0,960,544,0xb0000000); dibMarco(110,40,740,464); dibTitulo(138,56,32,ingles?"Achievements":"Logros",0x40c8ff); snprintf(b,60,"%d / %d",logrosHechos(),N); dibTitulo(740,60,26,b,0xffffff);
    static int hueco=-2; if(hueco==-2){ hueco=-1; InfoObj* f=239<(int)M.ccn.oi.size()?M.ccn.oi[239]:nullptr; if(f) for(auto* a:f->anim) if(a&&hueco<0) for(auto& d:a->dir) if(!d.img.empty()&&hueco<0) hueco=d.img[0]; }   // hueco del inventario del juego
    for(int i=0;i<N;i++){ float x=140.f+i%COL*68.5f,y=112.f+i/COL*72.f; if(hueco>=0) dibImagen(hueco,x-1,y-1,64,64); pinta(L[i].hecho?i:CANDADO,x+7,y+7,48); if(i==sel){ for(int k=0;k<4;k++) dibCaja(k==3?x+61:x-3,k==1?y+61:y-3,k<2?68:4,k<2?4:68,0xffffd040); } }
    const Logro& l=L[sel]; dibMarco(138,342,684,112); pinta(l.hecho?sel:CANDADO,156,358,80); bool v=l.hecho||ver; dibLetrero(256,356,26,v?nombre(l).c_str():"???",l.hecho?0x40c8ff:0xe8e8e8); dibLetrero(256,392,20,v?descr(l).c_str():"????",0xe8e8e8); dibLetrero(256,422,17,l.hecho?(ingles?"Unlocked":"Conseguido"):(ingles?"Locked":"Sin conseguir"),l.hecho?0x70e070:0xa0a0a0);
    dibLetrero(140,468,18,ingles?"Arrows: move   Cross: reveal   Circle: close":"Flechas: mover   Equis: revelar   C\xc3\xadrculo: cerrar",0xb0b0b0); }
void logrosAviso(){ if(cola.empty()||queda<=0) return; float a=queda>220?(240-queda)/20.f:queda<20?queda/20.f:1; float y=14-70*(1-a); const Logro& l=L[cola[0]]; dibMarco(250,y,460,66); pinta(cola[0],259,y+9,48); dibTitulo(322,y+9,19,ingles?"Achievement unlocked":"Logro conseguido",0x40c8ff); dibLetrero(322,y+34,20,nombre(l).c_str(),0xffffff); }
