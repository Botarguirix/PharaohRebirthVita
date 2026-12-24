#include "plat.h"
#include <vitaGL.h>
#include <psp2/ctrl.h>
#include <psp2/touch.h>
#include <psp2/display.h>
#include <psp2/kernel/clib.h>
#include <psp2/audioout.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/io/stat.h>
#include <psp2/io/fcntl.h>
#include <psp2/power.h>
#include <malloc.h>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <vector>
#ifndef CARPETA
#define CARPETA "ux0:data/pharaorebirth"
#endif
int _newlib_heap_size_user=96*1024*1024; unsigned int sceUserMainThreadStackSize=4*1024*1024;
// fopen no es seguro entre hilos en este SDK (la busca de un FILE libre no lleva candado): se envuelve con --wrap=__sfp (leccion de SeaSaltVita)
static SceKernelLwMutexWork gSfp __attribute__((aligned(16))); static int gSfpOk=sceKernelCreateLwMutex(&gSfp,"sfp",2,0,nullptr);
extern "C" void* __real___sfp(void* r); extern "C" void* __wrap___sfp(void* r){ if(gSfpOk>=0) sceKernelLockLwMutex(&gSfp,1,nullptr); void* f=__real___sfp(r); if(gSfpOk>=0) sceKernelUnlockLwMutex(&gSfp,1); return f; }
#include <malloc.h>
#include <psp2/apputil.h>
extern volatile uint32_t dondeVa; std::string imgCrudo();   // para el vigilante
#include <psp2/system_param.h>
#include <psp2/kernel/sysmem.h>
namespace plat {
#include "plat_gl.inc"
// La Vita no tiene L2/R2: mitad izquierda y derecha del panel trasero. El delantero hace de raton.
// Se elige en el menu MODS. "Solo arriba" deja libre el centro y la mitad de abajo, donde descansan los dedos (como en Valdis).
static int tactil=2; static bool soloArriba=true; void ponTactil(int m){ tactil=m==0?0:m==3?1:2; soloArriba=m==1; }
static void(*M)(int16_t*,int);
// El registro lo escribe un hilo de poca prioridad: abrir, escribir y cerrar en la tarjeta paraba el juego ~100 ms cada 10 s
static std::string colaReg; static Cerrojo& llaveReg(){ static Cerrojo c; return c; }
static void regVuelca(){ static Cerrojo uno; static bool ya=false; std::string s; uno.lock(); llaveReg().lock(); s.swap(colaReg); llaveReg().unlock(); if(!s.empty()){ SceUID h=sceIoOpen(CARPETA "/registro.txt",SCE_O_WRONLY|SCE_O_CREAT|(ya?SCE_O_APPEND:SCE_O_TRUNC),0666); ya=true; if(h>=0){ sceIoWrite(h,s.data(),s.size()); sceIoClose(h); } } uno.unlock(); }
static int hiloReg(SceSize,void*){ for(;;){ regVuelca(); sceKernelDelayThread(30000); } return 0; }
static int creaReg(){ int t=sceKernelCreateThread("registro",hiloReg,0x10000100+20,0x10000,0,SCE_KERNEL_CPU_MASK_USER_1,nullptr); if(t>=0) sceKernelStartThread(t,0,nullptr); return t; }
void registro(const char* f,...){ va_list a; char b[1056]; int h0=snprintf(b,32,"%7.2f ",sceKernelGetProcessTimeWide()/1e6); va_start(a,f); vsnprintf(b+h0,sizeof b-h0,f,a); va_end(a); sceClibPrintf("%s",b);
    Cerrojo& c=llaveReg(); c.lock(); colaReg+=b; c.unlock(); static int t=creaReg(); if(t<0) regVuelca(); }
// Vigilante: si pasan 10 s sin presentar un cuadro, apunta en que estaba y a que espera el hilo del juego
static volatile uint64_t latido=0; static SceUID principal=0;
static int vigila(SceSize,void*){ bool dicho=false; int64_t dif=0; for(;;){ sceKernelDelayThread(500000); { int64_t d=(int64_t)sceKernelGetSystemTimeWide()-(int64_t)sceKernelGetProcessTimeWide(); if(dif&&d-dif>1000000) registro("[parado] el sistema tuvo el juego en pausa %.1f s\n",(d-dif)/1e6); dif=d; } uint64_t l=latido,a=sceKernelGetProcessTimeWide(); if(!l||a<l+10000000){ dicho=false; continue; } if(dicho) continue; dicho=true; SceKernelThreadInfo i; memset(&i,0,sizeof i); i.size=sizeof i; sceKernelGetThreadInfo(principal,&i);
    registro("[cuelgue] %.0f s sin cuadro: donde %x, hilo estado %x espera %x id %x, %s\n",(a-l)/1e6,(unsigned)dondeVa,(unsigned)i.status,(unsigned)i.waitType,(unsigned)i.waitId,imgCrudo().c_str()); } return 0; }
bool iniciar(const char*){ principal=sceKernelGetThreadId(); { SceUID v=sceKernelCreateThread("vigila",vigila,0x10000100+15,0x4000,0,SCE_KERNEL_CPU_MASK_USER_1,nullptr); if(v>=0) sceKernelStartThread(v,0,nullptr); }
     { SceAppUtilInitParam a{}; SceAppUtilBootParam b{}; sceAppUtilInit(&a,&b); }
    scePowerSetArmClockFrequency(444); scePowerSetBusClockFrequency(222); scePowerSetGpuClockFrequency(222); scePowerSetGpuXbarClockFrequency(166); sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(),SCE_KERNEL_CPU_MASK_USER_0);
    sceIoMkdir("ux0:data",0777); sceIoMkdir(CARPETA,0777); sceIoMkdir(CARPETA "/partidas",0777); sceIoMkdir(CARPETA "/cache",0777); sceIoMkdir(CARPETA "/data",0777);
    SceIoStat st; if(sceIoGetstat("ur0:data/libshacccg.suprx",&st)<0 && sceIoGetstat("ur0:data/external/libshacccg.suprx",&st)<0) registro("[aviso] falta ur0:data/libshacccg.suprx\n");
    sceTouchSetSamplingState(SCE_TOUCH_PORT_FRONT,SCE_TOUCH_SAMPLING_STATE_START); sceTouchSetSamplingState(SCE_TOUCH_PORT_BACK,SCE_TOUCH_SAMPLING_STATE_START);
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG_WIDE); vglSetupRenderTargetScenesNum(1,4); /* mas escenas por cuadro en superficies (Momodora: ~10 ms menos de espera) */ vglInitExtended(0,960,544,8*1024*1024,SCE_GXM_MULTISAMPLE_NONE); vglWaitVblankStart(GL_TRUE);
    glViewport(0,0,960,544); glBase(); return true;
}
bool cuadro(Mando& m){
    SceCtrlData c{}; sceCtrlPeekBufferPositive(0,&c,1); uint32_t b=0;
    static const uint32_t t[][2]={{SCE_CTRL_UP,ARR},{SCE_CTRL_DOWN,ABA},{SCE_CTRL_LEFT,IZQ},{SCE_CTRL_RIGHT,DER},{SCE_CTRL_CROSS,CRUZ},{SCE_CTRL_CIRCLE,CIRC},{SCE_CTRL_SQUARE,CUAD},{SCE_CTRL_TRIANGLE,TRI},{SCE_CTRL_LTRIGGER,BOT_L},{SCE_CTRL_RTRIGGER,BOT_R},{SCE_CTRL_START,START},{SCE_CTRL_SELECT,SELECT}};
    for(auto& x:t) if(c.buttons&x[0]) b|=x[1];
    for(int p=0;p<2;p++) if(tactil&(1<<p)){ SceTouchData d{}; sceTouchPeek(p?SCE_TOUCH_PORT_BACK:SCE_TOUCH_PORT_FRONT,&d,1); for(unsigned i=0;i<d.reportNum;i++){ int x=d.report[i].x,y=d.report[i].y; if(p&&soloArriba&&(y<40||y>=420||x<120||x>=1800||(x>=820&&x<1100))) continue; b|=x<960?GAT_L:GAT_R; } }
    m.mb=0; if(!(tactil&1)){ SceTouchData d{}; sceTouchPeek(SCE_TOUCH_PORT_FRONT,&d,1); if(d.reportNum){ m.mx=d.report[0].x/2.f; m.my=d.report[0].y/2.f; m.mb=1; } }
    auto e=[](uint8_t v){ return (v-127.5f)/127.5f; }; m.lx=e(c.lx); m.ly=e(c.ly); m.rx=e(c.rx); m.ry=e(c.ry);
    m.pulsado=b&~m.b; m.b=b; return true;
}
void presentar(){ latido=sceKernelGetProcessTimeWide(); vglSwapBuffers(GL_FALSE); }
void sinEspera(){}
bool espanol(){ int l=0; sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_LANG,&l); return l==SCE_SYSTEM_PARAM_LANG_SPANISH; }
std::string memoria(){ struct mallinfo k=mallinfo(); SceKernelFreeMemorySizeInfo i{}; i.size=sizeof i; sceKernelGetFreeMemorySize(&i); double m=1048576.; double vt=vglMemTotal(VGL_MEM_VRAM)/m,vl=vglMemFree(VGL_MEM_VRAM)/m,rt=vglMemTotal(VGL_MEM_RAM)/m,rl=vglMemFree(VGL_MEM_RAM)/m; char b[300]; snprintf(b,300,"VRAM %.1f de %.0f MiB (tope 112)%s, monton %.1f de 96 MiB%s, RAM de vitaGL %.1f de %.0f, libre fuera %.1f",vt-vl,vt,vl<4?" [VMEM-bound] texturas":"",k.uordblks/m,k.uordblks/m>90?" [RAM-bound] datos del juego":"",rt-rl,rt,i.size_user/m); return b; }
void cerrar(){ regVuelca(); sceKernelExitProcess(0); }
static int arranca(SceSize,void* a){ (*(void(**)())a)(); return sceKernelExitDeleteThread(0); }
void hilo(void(*f)(),int n){ int t=sceKernelCreateThread("carga",arranca,0x10000100+8,0x20000,0,SCE_KERNEL_CPU_MASK_USER_0<<n,nullptr); if(t>=0) sceKernelStartThread(t,sizeof f,&f); }
void duerme(int ms){ sceKernelDelayThread(ms*1000); } void duermeUs(int us){ sceKernelDelayThread(us); }
#ifdef PGO_GEN
}
// Vuelca las medidas del compilador a un solo archivo; en el PC: gcov-tool merge-stream
// gcov.h no viene en VitaSDK: se declaran las dos funciones de libgcov que se usan
struct gcov_info; extern "C" void __gcov_info_to_gcda(const gcov_info*,void(*)(const char*,void*),void(*)(const void*,unsigned,void*),void*(*)(unsigned,void*),void*); extern "C" void __gcov_filename_to_gcfn(const char*,void(*)(const void*,unsigned,void*),void*);
#include <cstdlib>
extern "C" const struct gcov_info* const __start_gcov_info[]; extern "C" const struct gcov_info* const __stop_gcov_info[];
static void pgoDatos(const void* d,unsigned n,void* f){ fwrite(d,1,n,(FILE*)f); }
static void pgoNombre(const char* n,void* f){ __gcov_filename_to_gcfn(n,pgoDatos,f); }
static void* pgoPide(unsigned n,void*){ return malloc(n); }
namespace plat {
void pgoVuelca(){ FILE* f=fopen(CARPETA "/pgo.bin","wb"); if(!f) return; for(auto* p=__start_gcov_info;p!=__stop_gcov_info;++p) __gcov_info_to_gcda(*p,pgoNombre,pgoDatos,pgoPide,f); fclose(f); registro("[pgo] medidas guardadas\n"); }
#endif
Cerrojo::Cerrojo(){ auto* w=(SceKernelLwMutexWork*)memalign(16,sizeof(SceKernelLwMutexWork)); sceKernelCreateLwMutex(w,"candado",2,0,nullptr); p=w; } void Cerrojo::lock(){ sceKernelLockLwMutex((SceKernelLwMutexWork*)p,1,nullptr); } void Cerrojo::unlock(){ sceKernelUnlockLwMutex((SceKernelLwMutexWork*)p,1); }
double segundos(){ return sceKernelGetProcessTimeWide()/1e6; }
static int hiloSon(SceSize,void*){ int p=sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_MAIN,1024,48000,SCE_AUDIO_OUT_MODE_STEREO); if(p<0) return 0;
    static int16_t b[2][2048]; for(int i=0;;i^=1){ M(b[i],1024); sceAudioOutOutput(p,b[i]); } }
void sonido(void(*f)(int16_t*,int)){ M=f; int t=sceKernelCreateThread("sonido",hiloSon,0x10000100-20,0x10000,0,SCE_KERNEL_CPU_MASK_USER_1,nullptr); if(t>=0) sceKernelStartThread(t,0,nullptr); }
std::string recurso(const char* n){ return std::string("app0:")+n; }
std::string guardado(const char* n){ return std::string(CARPETA "/")+n; }
std::string partida(const char* n){ return guardado((std::string("partidas/")+n).c_str()); }
void carpeta(const std::string& r){ for(size_t i=1;i<=r.size();i++) if(i==r.size()||r[i]=='/'||r[i]=='\\') if(r[i-1]!=':'&&r[i-1]!='/') sceIoMkdir(r.substr(0,i).c_str(),0777); }
bool captura(const char* r){ static std::vector<uint8_t> o(960*544*3+54); presentar(); for(int i=0;i<4;i++) sceDisplayWaitVblankStart(); SceDisplayFrameBuf fb{}; fb.size=sizeof fb; if(sceDisplayGetFrameBuf(&fb,SCE_DISPLAY_SETBUF_NEXTFRAME)<0||!fb.base) return false; uint8_t c[54]={'B','M'}; auto u=[&](int i,uint32_t v){ memcpy(c+i,&v,4); }; u(2,(uint32_t)o.size()); u(10,54); u(14,40); u(18,960); u(22,544); c[26]=1; c[28]=24; memcpy(o.data(),c,54); for(int y=0;y<544;y++) for(int x=0;x<960;x++){ const uint8_t* q=(const uint8_t*)fb.base+((size_t)(543-y)*fb.pitch+x)*4; uint8_t* z=&o[54+((size_t)y*960+x)*3]; z[0]=q[2]; z[1]=q[1]; z[2]=q[0]; } SceUID h=sceIoOpen(guardado(r).c_str(),SCE_O_WRONLY|SCE_O_CREAT|SCE_O_TRUNC,0666); if(h<0) return false; sceIoWrite(h,o.data(),o.size()); sceIoClose(h); return true; }
}
