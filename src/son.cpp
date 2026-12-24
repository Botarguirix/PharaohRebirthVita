// Sonido: 32 canales como el original. Efectos en memoria; musica en OGG leida por trozos en otro hilo.
#include "motor.h"
#include "plat.h"
#include <vorbis/vorbisfile.h>
#include <algorithm>
#include <atomic>
#include <memory>
#include <mutex>
#ifdef __ARM_NEON
#include <arm_neon.h>
#endif
static const int NC=32,AN=65536;   // AN: cuadros del anillo de musica
struct Pcm { std::vector<int16_t> d; int ch=1,hz=44100; int64_t n=0; uint32_t uso=0; }; typedef std::shared_ptr<Pcm> PcmP;
struct Musica { FILE* f=nullptr; OggVorbis_File v{}; bool ok=false; int ch=2,hz=44100; int64_t total=0; std::vector<int16_t> an; std::atomic<uint32_t> es{0},le{0}; std::atomic<bool> fin{false},quita{false}; int quedan=1; std::string ruta; ~Musica(){ if(ok) ov_clear(&v); else if(f) fclose(f); } }; typedef std::shared_ptr<Musica> MusP;
struct Canal { PcmP p; MusP m; int h=-1; double pos=0; int64_t oido=0; int quedan=0; bool inf=false,pausa=false,vivo=false; int vol=100,frec=0; float vi=-1; }; static Canal C[NC]; static plat::Cerrojo mu; static std::unordered_map<int,PcmP> cache; static size_t enC=0; static uint32_t reloj=0; static int volG=100; static std::unordered_map<int,int> volM; static float aM=1,aE=1; static std::vector<MusP> cola; static double tMez=0; static int nMez=0; static bool hay=false;
#ifdef __vita__
static const size_t TOPE=40u<<20;   // caben todos los efectos del juego
#else
static const size_t TOPE=128u<<20;
#endif
static plat::Cerrojo mc;   // de la cache: la llenan el juego y el hilo que precarga
static PcmP carga(int h){ { std::lock_guard<plat::Cerrojo> q(mc); auto i=cache.find(h); if(i!=cache.end()){ i->second->uso=++reloj; return i->second; } } Sonido s; if(!M.ccn.sonido(h,s)){ static int av=0; if(av++<10) plat::registro("[sonido] no puedo leer la muestra %d\n",h); return nullptr; } PcmP p(new Pcm); p->ch=std::min(2,s.canales); p->hz=s.hz; int bs=s.bits/8; if(bs<1||s.canales<1) return nullptr; p->n=(int64_t)s.pcm.size()/bs/s.canales; p->d.resize((size_t)p->n*p->ch); for(int64_t k=0;k<p->n;k++) for(int c=0;c<p->ch;c++){ const uint8_t* q=&s.pcm[(size_t)(k*s.canales+c)*bs]; p->d[(size_t)k*p->ch+c]=bs==1?(int16_t)((q[0]-128)*256):(int16_t)rS16(q+bs-2); }
    std::lock_guard<plat::Cerrojo> cerrado(mc); { auto i=cache.find(h); if(i!=cache.end()){ i->second->uso=++reloj; return i->second; } } enC+=p->d.size()*2; while(enC>TOPE&&!cache.empty()){ auto v=cache.end(); for(auto q=cache.begin();q!=cache.end();++q) if(q->second.use_count()==1&&(v==cache.end()||q->second->uso<v->second->uso)) v=q; if(v==cache.end()) break; enC-=v->second->d.size()*2; cache.erase(v); } p->uso=++reloj; cache[h]=p; return p; }
static volatile bool quieto=false; void sonPausaTodo(bool p){ quieto=p; }
// Posiciones en coma fija 32.32: pasar de double a entero de 64 bits muestra a muestra costaba 0,3 ms por canal en la consola
#include "mezcla.inc"
static void mezcla(int16_t* o,int n){ static std::vector<float> z; double t0=plat::segundos(); z.assign((size_t)n*2,0.f); if(quieto){ memset(o,0,(size_t)n*4); return; } { std::lock_guard<plat::Cerrojo> q(mu); for(auto& c:C){ if(!c.vivo||c.pausa) continue; int vm=100; if(c.h>=0){ auto i=volM.find(c.h); if(i!=volM.end()) vm=i->second; } float v=c.vol*vm/10000.f*volG/100.f*(c.m?aM:aE)/32768; if(c.vi<0) c.vi=v; float dv=(v-c.vi)/n,g=c.vi;
        if(c.p){ const Pcm& p=*c.p; if(p.n<=0){ c.vivo=false; c.p=nullptr; continue; } const int16_t* d=p.d.data(); const uint64_t paso=std::max<uint64_t>(1,fijo((c.frec?c.frec:p.hz)/48000.0)),tope=(uint64_t)p.n<<32,seg=(uint64_t)(p.n-1)<<32; uint64_t x=fijo(c.pos);
            for(int i=0;i<n;){ if(x>=tope){ if(!c.inf&&--c.quedan<=0){ c.vivo=false; break; } x%=tope; }
                if(int m=cuantas(x,seg,paso,n-i)){ tramo(d,p.ch,x,paso,g,dv,&z[(size_t)i*2],m); i+=m; }
                for(;i<n&&x>=seg&&x<tope;i++,x+=paso,g+=dv){ const int16_t* q=d+(size_t)(p.n-1)*p.ch; z[i*2]+=q[0]*g; z[i*2+1]+=q[p.ch-1]*g; } }   // la ultima muestra no tiene siguiente
            c.pos=x/4294967296.0; }
        else if(c.m&&c.m->ok){ Musica& m=*c.m; const uint32_t e=m.es.load(std::memory_order_acquire),l=m.le; const uint64_t paso=std::max<uint64_t>(1,fijo((c.frec?c.frec:m.hz)/48000.0)); uint64_t x=fijo(c.pos); const int16_t* d=m.an.data(); const int k1=m.ch-1;
            const uint64_t fin=e-l>1?(uint64_t)(e-l-1)<<32:0; const uint32_t l0=l&(AN-1); for(int i=0;i<n;){ if(x>=fin){ if(m.fin) c.vivo=false; break; }
                const uint32_t v=(l0+(uint32_t)(x>>32))&(AN-1),k0=(uint32_t)(x>>32)-v; uint64_t y=x-((uint64_t)k0<<32); const uint64_t hasta=std::min(fin-((uint64_t)k0<<32),(uint64_t)(AN-1)<<32);   // y: posicion dentro del anillo
                if(int s=v<(uint32_t)AN-1?cuantas(y,hasta,paso,n-i):0){ tramo(d,m.ch,y,paso,g,dv,&z[(size_t)i*2],s); i+=s; x=y+((uint64_t)k0<<32); continue; }
                const int16_t *a=d+(size_t)v*m.ch,*b=d; const float f=(uint32_t)x*F32; z[i*2]+=(a[0]+(b[0]-a[0])*f)*g; z[i*2+1]+=(a[k1]+(b[k1]-a[k1])*f)*g; i++; x+=paso; g+=dv; }   // salto del final al principio del anillo
            const uint32_t k=std::min((uint32_t)(x>>32),e-l); m.le.store(l+k,std::memory_order_release); c.oido+=k; c.pos=(x-((uint64_t)k<<32))/4294967296.0; }
        c.vi=v; if(!c.vivo){ c.p=nullptr; if(c.m){ c.m->quita=true; c.m=nullptr; } } } }
    aEnteros(z.data(),o,n*2); tMez+=plat::segundos()-t0; nMez++; }
static void hilo(){ static std::vector<MusP> v; for(;;){ { std::lock_guard<plat::Cerrojo> q(mu); v=cola; } for(auto& p:v){ Musica& m=*p; if(m.quita) continue; if(!m.ok){ m.f=fopen(m.ruta.c_str(),"rb"); if(!m.f||ov_open(m.f,&m.v,nullptr,0)<0){ plat::registro("[musica] no puedo abrir %s\n",m.ruta.c_str()); m.fin=true; m.quita=true; continue; } vorbis_info* i=ov_info(&m.v,-1); m.ch=std::min(2,i->channels); m.hz=(int)i->rate; m.total=ov_pcm_total(&m.v,-1); m.an.resize((size_t)AN*m.ch); std::lock_guard<plat::Cerrojo> q(mu); m.ok=true; }
            for(int k=0;k<16&&!m.fin;k++){ uint32_t e=m.es,l=m.le.load(std::memory_order_acquire); if(e-l>AN-4096) break; int s,c=std::min<int>(2048,AN-e%AN); long r=ov_read(&m.v,(char*)&m.an[(size_t)(e%AN)*m.ch],c*2*m.ch,0,2,1,&s); if(r<=0){ if(m.quedan==0||--m.quedan>0){ if(ov_pcm_seek(&m.v,0)) m.fin=true; } else m.fin=true; continue; } m.es.store(e+(uint32_t)(r/2/m.ch),std::memory_order_release); } }
        v.clear(); { std::vector<MusP> fuera; { std::lock_guard<plat::Cerrojo> q(mu); for(size_t i=0;i<cola.size();) if(cola[i]->quita){ fuera.push_back(cola[i]); cola.erase(cola.begin()+i); } else i++; } } plat::duerme(10); } }
static void para(Canal& c){ if(c.m) c.m->quita=true; c.m=nullptr; c.p=nullptr; c.vivo=false; c.h=-1; }
static Canal* elige(int canal){ if(canal>0) return canal<=NC?&C[canal-1]:nullptr; for(int i=0;i<NC;i++) if(!C[i].vivo) return &C[i]; return nullptr; }
static void pone(Canal& c,int veces){ c.pos=0; c.oido=0; c.inf=veces<=0; c.quedan=veces; c.pausa=false; c.frec=0; c.vi=-1; c.vivo=true; }
// Como el original, todos los efectos en memoria: leer uno a mitad de sala paraba el juego ~117 ms
static void precarga(){ double t0=plat::segundos(); int k=0; for(int h=0;h<M.ccn.nSonidos();h++) if(M.ccn.haySonido(h)&&carga(h)){ k++; plat::duerme(2); } plat::registro("[sonido] %d efectos en memoria (%.1f MiB) en %.1f s\n",k,enC/1048576.,plat::segundos()-t0); }
void sonInicia(){ hay=true; plat::hilo(precarga,2); plat::hilo(hilo,1); plat::sonido(mezcla); }
void sonMudo(){ hay=true; plat::hilo(hilo,1); } void sonMudoPaso(){ static int16_t b[800*2]; for(int i=0;i<200;i++){ bool falta=false; { std::lock_guard<plat::Cerrojo> q(mu); for(auto& c:C) if(c.vivo&&!c.pausa&&c.m&&!c.m->fin&&(!c.m->ok||c.m->es-c.m->le<4096)) falta=true; } if(!falta) break; plat::duerme(1); } mezcla(b,800); }   // pruebas rapidas: la musica corre sin sonar, un paso de juego cada vez
void sonToca(int h,int canal,int veces){ if(!hay||h<0) return; std::unique_lock<plat::Cerrojo> q(mu); q.unlock(); PcmP p=carga(h); if(!p) return; q.lock(); Canal* c=elige(canal); if(!c) return; int v=canal>0?c->vol:100; para(*c); c->p=p; c->h=h; c->vol=v; pone(*c,veces); }
void sonArchivo(const U16& f,int canal,int veces){ if(!hay) return; MusP m(new Musica); m->ruta=rutaLee(f); m->quedan=std::max(0,veces); std::lock_guard<plat::Cerrojo> q(mu); Canal* c=elige(canal); if(!c) return; int v=canal>0?c->vol:100; para(*c); c->m=m; c->vol=v; pone(*c,veces); cola.push_back(m); }
#define CANAL(c) std::lock_guard<plat::Cerrojo> q(mu); if((c)<1||(c)>NC)
void sonPara(int c){ CANAL(c) return; para(C[c-1]); } void sonParaMuestra(int h){ std::lock_guard<plat::Cerrojo> q(mu); for(auto& c:C) if(c.vivo&&c.h==h) para(c); } void sonParaTodo(){ std::lock_guard<plat::Cerrojo> q(mu); for(auto& c:C) para(c); }
void sonPausa(int c,bool p){ std::lock_guard<plat::Cerrojo> q(mu); if(c<=0){ for(auto& k:C) k.pausa=p; return; } if(c<=NC) C[c-1].pausa=p; }
void sonVol(int c,int v){ CANAL(c) return; C[c-1].vol=std::max(0,std::min(100,v)); } void sonVolMuestra(int h,int v){ std::lock_guard<plat::Cerrojo> q(mu); volM[h]=std::max(0,std::min(100,v)); } void sonVolGeneral(int v){ std::lock_guard<plat::Cerrojo> q(mu); volG=std::max(0,std::min(100,v)); }
void sonFrec(int c,int f){ CANAL(c) return; C[c-1].frec=f>0?std::min(f,200000):0; } void sonFrecMuestra(int h,int f){ std::lock_guard<plat::Cerrojo> q(mu); for(auto& c:C) if(c.vivo&&c.h==h) c.frec=f>0?std::min(f,200000):0; }
// Sin candado: solo el juego enciende canales; el mezclador, como mucho, los apaga. Esperarle paraba el juego
static inline bool viva(const Canal& c){ return *(const volatile bool*)&c.vivo; }
bool sonSuena(int h){ for(auto& c:C) if(c.h==h&&viva(c)) return true; return false; } bool sonCanal(int c){ return c>=1&&c<=NC&&viva(C[c-1]); }
int sonPos(int c){ CANAL(c) return 0; Canal& k=C[c-1]; if(!k.vivo) return 0; if(k.p) return (int)(k.pos*1000/std::max(1,k.p->hz)); if(!k.m->ok) return 0; int64_t p=k.oido; if(k.m->total>0) p%=k.m->total; return (int)(p*1000/k.m->hz); }
int sonDur(int c){ CANAL(c) return 0; Canal& k=C[c-1]; if(!k.vivo) return 0; if(k.p) return (int)(k.p->n*1000/std::max(1,k.p->hz)); return k.m->ok?(int)(k.m->total*1000/k.m->hz):0; }
int sonVolDe(int h){ std::lock_guard<plat::Cerrojo> q(mu); auto i=volM.find(h); return i==volM.end()?100:i->second; } void sonAjuste(float m,float e){ std::lock_guard<plat::Cerrojo> q(mu); aM=m; aE=e; }
std::string sonEstado(){ std::lock_guard<plat::Cerrojo> q(mu); int v=0; for(auto& c:C) v+=c.vivo; char b[120]; snprintf(b,120,"%d canales, %.2f ms por mezcla, %.1f MiB de efectos",v,nMez?tMez*1000/nMez:0.,enC/1048576.); tMez=0; nMez=0; return b; }
