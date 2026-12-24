// Lector de los datos de Fusion 2 (build 284 Unicode) desde usagi.exe, sin convertir nada.
#pragma once
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <unordered_map>
typedef std::u16string U16;
typedef std::vector<uint8_t> Bytes;
static inline uint16_t rU16(const uint8_t* p){ uint16_t v; memcpy(&v,p,2); return v; }
static inline int16_t rS16(const uint8_t* p){ int16_t v; memcpy(&v,p,2); return v; }
static inline uint32_t rU32(const uint8_t* p){ uint32_t v; memcpy(&v,p,4); return v; }
static inline int32_t rS32(const uint8_t* p){ int32_t v; memcpy(&v,p,4); return v; }
static inline float rF32(const uint8_t* p){ float v; memcpy(&v,p,4); return v; }
static inline double rF64(const uint8_t* p){ double v; memcpy(&v,p,8); return v; }
struct AnimDir { uint8_t minV=0,maxV=0; uint16_t repite=0,vuelta=0; std::vector<uint16_t> img; };
struct Anim { AnimDir dir[32]; uint32_t tiene=0; uint8_t tri[32],anti[32]; };   // tri/anti: direccion existente mas proxima en cada sentido (bit 0x40 = la preferida)
struct InfoObj {
    int handle=0,tipo=0; uint16_t flags=0; uint32_t tinta=0,tintaP=0; std::string nombre; Bytes prop,fx;
    uint32_t oe=0; int16_t cual[8]; uint16_t flags2=0,pref=0;            // ObjectCommon
    std::vector<Anim*> anim; std::vector<int16_t> animDe;   // animDe[n]: animacion que se usa al pedir la n
    uint32_t dirIni=0; std::vector<int32_t> val; std::vector<U16> str; uint32_t valFlags=0;
    int obst=0,colis=0,ancho=0,alto=0,imagen=-1,forma=0,relleno=0;       // fondos
};
struct Capa { uint32_t flags; float cx,cy; int nFondo,primero; std::string nombre; };
struct Inst { int handle,oi,x,y,padreT,padreH,capa; };
struct Param { int16_t cod; const uint8_t* d; uint16_t n; };
struct Cuadro { std::string nombre; int w=0,h=0; uint32_t fondo=0,flags=0; int vx1=0,vy1=0,vx2=0,vy2=0; std::vector<Capa> capas; std::vector<Inst> inst; Bytes ev; };
struct Imagen { int w=0,h=0,hx=0,hy=0,ax=0,ay=0; uint8_t gm=0,fl=0; uint32_t transp=0; Bytes px; };  // px = RGBA
struct Medida { uint16_t w,h; int16_t hx,hy,ax,ay; uint32_t off,comp; uint8_t alfa; };
struct Sonido { int canales=0,hz=0,bits=0; Bytes pcm; std::string nombre; };
struct Fuente { int alto=0,peso=400; bool cursiva=false; U16 nombre; };
struct CCN {
    std::string nombreCuadro(int n); std::string nombre; int hz=60; int nCuadros=0; std::vector<uint16_t> orden;
    std::vector<InfoObj*> oi; std::vector<Fuente> fuentes; std::vector<int32_t> glob; std::vector<U16> globS; int vidas=0;
    bool abrir(const char* ruta);
    bool cuadro(int n,Cuadro& c);                  // n = indice en el orden de la aplicacion
    bool imagen(int h,Imagen& im); const Medida& medida(int h) const { static const Medida z{}; return h>=0&&h<(int)med.size()?med[h]:z; }
    bool sonido(int h,Sonido& s); int nSonidos() const { return (int)son.size(); } bool haySonido(int h) const { return h>=0&&h<nSonidos()&&son[h].tam; } int sonidoPorNombre(const std::string& n) const;
    int nImagenes() const { return (int)med.size(); }
    std::string cacheMedidas;                      // archivo donde guardar las medidas de las imagenes (leerlas todas cuesta)
private:
    struct Bloque { uint16_t id,fl; uint32_t off,tam; };
    void* f=nullptr; uint8_t T[256]; std::vector<Bloque> frames; std::vector<Medida> med; struct Son{ uint32_t off,tam,comp; int nl; std::string nombre; }; std::vector<Son> son; std::unordered_map<std::string,int> sonNom; uint32_t tamArch=0;
    bool medidas(uint32_t off);
    bool lee(uint32_t off,void* d,uint32_t n); std::vector<Bloque> lista(uint32_t q,uint32_t fin,bool uno=false); Bytes datos(const Bloque& b); void objeto(const std::vector<Bloque>& L);
};
std::string utf8(const U16& s); U16 u16(const std::string& s);
U16 cad16(const uint8_t* p,size_t max);
