// Dibujo: escena a 640x480 en una textura y luego escalada a la pantalla. Color con alfa ya multiplicado: normal y suma usan la misma mezcla.
#include "motor.h"
#include "logros.h"
#include "plat.h"
#include "gl.h"
#include "img.h"
#include "mods.h"
#include <algorithm>
#include <map>
#include <list>
#ifdef __GNUC__
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_STATIC
#include "stb_truetype.h"
#pragma GCC diagnostic pop
#ifndef __vita__
#define X(t,n) t p_##n;
GLX(X)
#undef X
#endif
#ifndef __vita__
static PFNGLCOMPRESSEDTEXIMAGE2DPROC pglCT; static PFNGLCOMPRESSEDTEXSUBIMAGE2DPROC pglCS;
#define glCompressedTexSubImage2D pglCS
#define glCompressedTexImage2D pglCT
#ifndef GL_COMPRESSED_RGBA_S3TC_DXT5_EXT
#define GL_COMPRESSED_RGBA_S3TC_DXT5_EXT 0x83F3
#endif
#endif
using plat::registro; using plat::Vert;
// ---- programas
struct Prog { GLuint id=0; GLint esc=-1,p=-1,r=-1; }; enum { P_BASE,P_INV,P_PROF,P_SUAVE,P_LENTE,P_N }; static Prog pr[P_N]; static int prAct=-1; static float escAct[4]={0,0,0,0};
static const char* VS="attribute vec2 in_Position; attribute vec4 in_Colour; attribute vec2 in_TextureCoord; varying vec2 v_t; varying vec4 v_c; uniform vec4 u_esc;\nvoid main(){ gl_Position=vec4(in_Position*u_esc.xy+u_esc.zw,0.0,1.0); v_t=in_TextureCoord; v_c=in_Colour; }\n";
#define CAB "precision highp float; varying vec2 v_t; varying vec4 v_c; uniform sampler2D u_tex;\n"
static const char* FS[P_N]={
    CAB "void main(){ vec4 t=texture2D(u_tex,v_t); gl_FragColor=vec4(t.rgb*t.a*v_c.rgb,t.a*v_c.a); }\n",
    CAB "void main(){ vec4 t=texture2D(u_tex,v_t); gl_FragColor=vec4((vec3(1.0)-t.rgb)*t.a*v_c.rgb,t.a*v_c.a); }\n",
    CAB "uniform vec4 u_p;\nvoid main(){ vec4 t=texture2D(u_tex,v_t); float k=u_p.x*1.001; vec3 c=t.rgb; if(k>0.0) c=clamp(floor((c+vec3(u_p.y))/k)*k,0.0,1.0); gl_FragColor=vec4(c*t.a*v_c.rgb,t.a*v_c.a); }\n",
    CAB "uniform sampler2D u_bg; uniform vec4 u_r;\nvoid main(){ vec3 L=texture2D(u_tex,v_t).rgb; vec3 B=texture2D(u_bg,v_t*u_r.xy+u_r.zw).rgb; vec3 a=2.0*B*L+B*B*(vec3(1.0)-2.0*L); vec3 b=sqrt(B)*(2.0*L-vec3(1.0))+2.0*B*(vec3(1.0)-L); vec3 c=mix(a,b,step(vec3(0.5),L)); gl_FragColor=vec4(c*v_c.a,v_c.a); }\n",
    CAB "uniform sampler2D u_bg; uniform vec4 u_r; uniform vec4 u_p;\nvoid main(){ float h=u_p.y+texture2D(u_tex,v_t).r*u_p.x; vec2 q=(v_t+vec2((h-1.0)*0.5))/h; vec3 c=texture2D(u_bg,clamp(q,0.0,1.0)*u_r.xy+u_r.zw).rgb; gl_FragColor=vec4(c*v_c.a,v_c.a); }\n" };
static GLuint compila(GLenum t,const std::string& s){ GLuint h=glCreateShader(t); const char* p=s.c_str(); glShaderSource(h,1,&p,nullptr); glCompileShader(h); GLint ok=0; glGetShaderiv(h,GL_COMPILE_STATUS,&ok); if(!ok){ char b[1500]=""; GLsizei n=0; glGetShaderInfoLog(h,sizeof b,&n,b); registro("[shader] %s\n",b); return 0; } return h; }
#ifdef __vita__
static std::string adapta(const char* t){ std::string o; for(const char* p=t;*p;p++){ if(*p=='\n'){ if(!o.empty()&&o.back()!='\n') o+='\n'; continue; } if(*p==' '&&!o.empty()&&o.back()=='\n') continue; o+=*p; if(*p==';'||*p=='{'||*p=='}') o+='\n'; } return o; }   // el traductor de vitaGL quiere una instruccion por linea
#else
static std::string adapta(const char* s){ return std::string("#version 100\n")+s; }
#endif
static bool enlaza(Prog& P,const char* v,const char* f){
#ifdef __vita__
    vglSetSemanticBindingMode(VGL_MODE_SHADER_PAIR);
#endif
    GLuint a=compila(GL_VERTEX_SHADER,adapta(v)),b=compila(GL_FRAGMENT_SHADER,adapta(f)); if(!a||!b) return false; P.id=glCreateProgram(); glAttachShader(P.id,a); glAttachShader(P.id,b); glBindAttribLocation(P.id,0,"in_Position"); glBindAttribLocation(P.id,1,"in_Colour"); glBindAttribLocation(P.id,2,"in_TextureCoord"); glLinkProgram(P.id); GLint ok=0; glGetProgramiv(P.id,GL_LINK_STATUS,&ok); if(!ok){ registro("[shader] no enlaza\n"); return false; }
    P.esc=glGetUniformLocation(P.id,"u_esc"); P.p=glGetUniformLocation(P.id,"u_p"); P.r=glGetUniformLocation(P.id,"u_r"); glUseProgram(P.id); GLint u=glGetUniformLocation(P.id,"u_tex"); if(u>=0) glUniform1i(u,0); u=glGetUniformLocation(P.id,"u_bg"); if(u>=0) glUniform1i(u,1); return true; }
// ---- texturas del juego: recortadas a lo que se ve y soltadas por antiguedad
struct Tex { GLuint id=0; int w=0,h=0,rx=0,ry=0,rw=0,rh=0,tw=0,th=0,ux=0,uy=0,hoja=-1; uint32_t uso=0; size_t tam=0; std::list<int>::iterator it; }; static std::unordered_map<int,Tex> texs; static std::list<int> orden; static size_t vram=0,vramMax=0; static int subidas=0,tarde=0; static double tSub=0;
#ifdef __vita__
static size_t TOPE=72u<<20;
#else
static size_t TOPE=512u<<20;
#endif
static GLuint hazTex(int w,int h,const void* p,bool suave){ GLuint t; glGenTextures(1,&t); glBindTexture(GL_TEXTURE_2D,t); glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,p); GLint f=suave?GL_LINEAR:GL_NEAREST; glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,f); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,f); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE); return t; }
static void vacia(); static uint32_t cuadroN=1; static bool adelanta=true;

// Hojas DXT5 de 2048x2048 compartidas: vitaGL redondea cada textura comprimida a potencia de dos (82 MiB se volvian 148) y hacia miles de reservas pequenas
static const int LH=2048,BH=LH/4; static const size_t MH=(size_t)LH*LH;
struct Hoja { GLuint id=0; uint8_t* mem=nullptr; struct Tr{ int x,y,w; }; std::vector<Tr> s; uint32_t uso=0; std::vector<int> den; }; static std::vector<Hoja> hojas; static uint32_t mor[BH];
static bool cabe(Hoja& h,int w,int a,int& X,int& Y){ int mejor=1<<30,I=-1; auto& s=h.s; for(size_t i=0;i<s.size();i++){ int x=s[i].x,y=0,q=w; if(x+w>BH) break; for(size_t j=i;q>0;j++){ y=std::max(y,s[j].y); q-=s[j].w; } if(y+a<=BH&&y+a<mejor){ mejor=y+a; I=(int)i; X=x; Y=y; } } if(I<0) return false;
    s.insert(s.begin()+I,{X,Y+a,w}); for(size_t j=I+1;j<s.size();){ int fin=s[j-1].x+s[j-1].w; if(s[j].x>=fin) break; int q=fin-s[j].x; if(q>=s[j].w) s.erase(s.begin()+j); else { s[j].x+=q; s[j].w-=q; break; } } for(size_t j=0;j+1<s.size();) if(s[j].y==s[j+1].y){ s[j].w+=s[j+1].w; s.erase(s.begin()+j+1); } else j++; return true; }
static void limpiaHoja(Hoja& h){ if(h.uso+3>=cuadroN){ vacia(); glFinish(); } for(int k:h.den) texs.erase(k); h.den.clear(); h.s.assign(1,{0,0,BH}); h.uso=0; }
static int creaHoja(){ Hoja h; glGenTextures(1,&h.id); glBindTexture(GL_TEXTURE_2D,h.id);
#ifdef __vita__
    glCompressedTexImage2D(GL_TEXTURE_2D,0,GL_COMPRESSED_RGBA_S3TC_DXT5_EXT,LH,LH,0,(GLsizei)MH,nullptr); h.mem=(uint8_t*)vglGetTexDataPointer(GL_TEXTURE_2D); if(!h.mem||glGetError()!=GL_NO_ERROR){ glDeleteTextures(1,&h.id); return -1; }
#else
    { Bytes z(MH); glCompressedTexImage2D(GL_TEXTURE_2D,0,GL_COMPRESSED_RGBA_S3TC_DXT5_EXT,LH,LH,0,(GLsizei)MH,z.data()); }
#endif
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE); h.s.assign(1,{0,0,BH}); vram+=MH; vramMax=std::max(vramMax,vram); hojas.push_back(std::move(h)); return (int)hojas.size()-1; }
static void pinta(Hoja& h,int bx,int by,int bw,int bh,const uint8_t* d){
#ifdef __vita__
    if(!mor[1]) for(int i=0;i<BH;i++){ uint32_t m=0; for(int b=0;b<9;b++) m|=(uint32_t)(i>>b&1)<<(2*b); mor[i]=m; }   // orden de la GPU: bits de fila y columna intercalados
    for(int y=0;y<bh;y++){ uint32_t f=mor[by+y]; for(int x=0;x<bw;x++,d+=16){ uint32_t* o=(uint32_t*)(h.mem+((size_t)(f|mor[bx+x]<<1)<<4)); uint32_t q[4]; memcpy(q,d,16); o[0]=q[0]; o[1]=q[1]; o[2]=q[2]; o[3]=q[3]; } }
#else
    vacia(); glBindTexture(GL_TEXTURE_2D,h.id); glCompressedTexSubImage2D(GL_TEXTURE_2D,0,bx*4,by*4,bw*4,bh*4,GL_COMPRESSED_RGBA_S3TC_DXT5_EXT,bw*bh*16,d);
#endif
}
static int hueco(int bw,int bh,int& X,int& Y,bool echa){ for(int i=(int)hojas.size()-1;i>=0;i--) if(cabe(hojas[i],bw,bh,X,Y)) return i; if(vram+MH<=TOPE){ int i=creaHoja(); if(i>=0&&cabe(hojas[i],bw,bh,X,Y)) return i; } if(!echa) return -1; int v=-1; for(int i=0;i<(int)hojas.size();i++) if(hojas[i].uso<cuadroN&&(v<0||hojas[i].uso<hojas[v].uso)) v=i; if(v<0||bw>BH||bh>BH) return -1; limpiaHoja(hojas[v]); return cabe(hojas[v],bw,bh,X,Y)?v:-1; }
static void sueltaUna(int k){ auto j=texs.find(k); if(j->second.id) glDeleteTextures(1,&j->second.id); vram-=j->second.tam; orden.erase(j->second.it); texs.erase(j); }
static void suelta(){ while(vram>TOPE&&!orden.empty()&&texs[orden.front()].uso+1<cuadroN) sueltaUna(orden.front()); vramMax=std::max(vramMax,vram); }
static Tex* mete(int k,Pieza& p,uint32_t uso,bool echa){ Tex t; t.uso=uso; t.w=p.w; t.h=p.h; t.rx=p.rx; t.ry=p.ry; t.rw=p.rw; t.rh=p.rh; t.tw=p.tw; t.th=p.th;
    if(p.fmt==1){ int X=0,Y=0,i=hueco(p.tw/4,p.th/4,X,Y,echa); if(i<0){ static int av=0; if(echa&&av++<20) registro("[VMEM-bound] no cabe la imagen %d (%dx%d): %d hojas, todas en uso en este cuadro\n",k,p.tw,p.th,(int)hojas.size()); return nullptr; } Hoja& h=hojas[i]; pinta(h,X,Y,p.tw/4,p.th/4,p.px.data()); h.den.push_back(k); h.uso=std::max(h.uso,uso); t.id=h.id; t.hoja=i; t.ux=X*4; t.uy=Y*4; t.tw=t.th=LH; subidas++; }
    else if(p.fmt==2){ t.id=hazTex(p.tw,p.th,p.px.data(),false); t.tam=p.px.size(); vram+=t.tam; subidas++; t.it=orden.insert(orden.end(),k); } return &(texs[k]=t); }
static const Tex* tex(int img,bool entera=false){ if(img<0) return nullptr; int k=entera?img|1<<24:img; auto i=texs.find(k); if(i!=texs.end()){ Tex& t=i->second; if(t.hoja>=0) hojas[t.hoja].uso=cuadroN; else if(t.id&&t.uso!=cuadroN) orden.splice(orden.end(),orden,t.it); t.uso=cuadroN; return t.id?&t:nullptr; }
    double t0=plat::segundos(); vacia(); PiezaP p; if(entera){ p.reset(new Pieza); Imagen im; if(M.ccn.imagen(img,im)&&im.w&&im.h){ p->w=p->rw=p->tw=im.w; p->h=p->rh=p->th=im.h; p->fmt=2; p->px.swap(im.px); } } else p=imgPieza(img); Tex* t=mete(k,*p,cuadroN,true); suelta(); tSub+=plat::segundos()-t0; tarde++; return t&&t->id?t:nullptr; }
// ---- lienzos de 640x480
struct Lienzo { GLuint t=0,f=0; }; static Lienzo esc[2],foto; static int cual=0; static Lienzo* dest=nullptr; static GLuint blanca; static bool hayFoto=false;
static void hazLienzo(Lienzo& l,bool suave){ l.t=hazTex(640,480,nullptr,suave); glGenFramebuffers(1,&l.f); glBindFramebuffer(GL_FRAMEBUFFER,l.f); glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,l.t,0); if(glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE) registro("[gl] lienzo incompleto\n"); glViewport(0,0,640,480); glClearColor(0,0,0,1); glClear(GL_COLOR_BUFFER_BIT); }
static std::vector<Vert> vs; static GLuint tAct=0,tBg=0; static int pAct=0; static float upAct[4],urAct[4]; static int nLlam=0,nVert=0;
static void vacia(){ if(vs.empty()) return; Prog& p=pr[pAct]; if(prAct!=pAct){ glUseProgram(p.id); prAct=pAct; } glUniform4fv(p.esc,1,escAct); if(p.p>=0) glUniform4fv(p.p,1,upAct); if(p.r>=0){ glUniform4fv(p.r,1,urAct); glActiveTexture(GL_TEXTURE1); glBindTexture(GL_TEXTURE_2D,tBg); glActiveTexture(GL_TEXTURE0); }
    glBindTexture(GL_TEXTURE_2D,tAct); glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,sizeof(Vert),&vs[0].x); glVertexAttribPointer(1,4,GL_UNSIGNED_BYTE,GL_TRUE,sizeof(Vert),&vs[0].r); glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,sizeof(Vert),&vs[0].u); glDrawArrays(GL_TRIANGLES,0,(GLsizei)vs.size()); nLlam++; nVert+=(int)vs.size(); vs.clear(); }
static void hacia(Lienzo* l){ vacia(); dest=l; glBindFramebuffer(GL_FRAMEBUFFER,l?l->f:0); if(l){ glViewport(0,0,640,480); escAct[0]=2/640.f; escAct[1]=2/480.f; escAct[2]=escAct[3]=-1; } else { glViewport(0,0,960,544); escAct[0]=2/960.f; escAct[1]=-2/544.f; escAct[2]=-1; escAct[3]=1; } }
static void usa(GLuint t,int p){ if(t!=tAct||p!=pAct||p>=P_PROF||vs.size()>6000){ vacia(); tAct=t; pAct=p; } }
struct Col { uint8_t r,g,b,a; }; static Col color(uint32_t filtro,bool suma){ uint32_t a=filtro>>24; auto m=[&](uint32_t c){ return (uint8_t)((c*a+127)/255); }; return {m(filtro>>16&255),m(filtro>>8&255),m(filtro&255),(uint8_t)(suma?0:a)}; }
static void quad(const float* x,const float* y,float u0,float v0,float u1,float v1,Col c){ Vert q[4]={{x[0],y[0],u0,v0,c.r,c.g,c.b,c.a},{x[1],y[1],u1,v0,c.r,c.g,c.b,c.a},{x[2],y[2],u0,v1,c.r,c.g,c.b,c.a},{x[3],y[3],u1,v1,c.r,c.g,c.b,c.a}}; for(int i:{0,1,2,2,1,3}) vs.push_back(q[i]); }
static void rect(float x,float y,float w,float h,float u0,float v0,float u1,float v1,Col c){ float X[4]={x,x+w,x,x+w},Y[4]={y,y,y+h,y+h}; quad(X,Y,u0,v0,u1,v1,c); }
static GLuint fondoActual(){ vacia(); Lienzo* a=dest; if(a!=&esc[cual]) return a->t; cual^=1; Lienzo* b=&esc[cual]; GLuint t=a->t; hacia(b); glDisable(GL_BLEND); usa(t,P_BASE); rect(0,0,640,480,0,0,1,1,{255,255,255,255}); vacia(); glEnable(GL_BLEND); return t; }
// ---- texto con las letras del juego
struct FTT { Bytes b; stbtt_fontinfo f; std::vector<std::string> nom; }; static std::vector<FTT*> ttf; static std::unordered_map<std::string,FTT*> porNombre; static const int LA=1024; static GLuint atlas; static uint32_t* atlasMem=nullptr; static int aX=1,aY=1,aH=0; static uint32_t atlasV=1;
struct Letra { int x,y,w,h,dx,dy; float av; bool ok; }; static std::map<std::tuple<FTT*,int,int>,Letra> letras;
struct Renglones { std::vector<Vert> v; uint32_t ver=0; int alto=0; };
static std::string baja(std::string s){ for(char& c:s) if(c>='A'&&c<='Z') c+=32; return s; }
void dibCargaFuente(const std::string& ruta){ for(auto* t:ttf) for(auto& n:t->nom) if(n==ruta) return; FILE* a=fopen(ruta.c_str(),"rb"); if(!a){ registro("[letras] falta %s\n",ruta.c_str()); return; } FTT* t=new FTT; fseek(a,0,SEEK_END); t->b.resize(ftell(a)); fseek(a,0,SEEK_SET); bool ok=fread(t->b.data(),1,t->b.size(),a)==t->b.size(); fclose(a); if(!ok||!stbtt_InitFont(&t->f,t->b.data(),stbtt_GetFontOffsetForIndex(t->b.data(),0))){ delete t; return; }
    t->nom.push_back(ruta); std::string l; for(int id:{1,4}) for(int len:{0x409,0x411}){ int n=0; const char* s=stbtt_GetFontNameString(&t->f,&n,3,1,len,id); if(!s) continue; U16 u; for(int i=0;i+1<n;i+=2) u+=(char16_t)((uint8_t)s[i]<<8|(uint8_t)s[i+1]); std::string k=baja(utf8(u)); porNombre[k]=t; l+=" '"+k+"'"; } ttf.push_back(t); registro("[letras] %s:%s\n",ruta.c_str(),l.c_str()); atlasV++; }
static FTT* buscaFuente(const std::string& n){ auto i=porNombre.find(baja(n)); if(i!=porNombre.end()) return i->second; static std::map<std::string,bool> av; if(!av[n]){ av[n]=true; registro("[letras] no esta '%s', uso otra del juego\n",n.c_str()); } return ttf.empty()?nullptr:ttf.back(); }
static FTT* fMods=nullptr; static bool original=false;   // letra elegida en MODS
static float altoDe(FTT* f,int c,bool ancho){ int g=stbtt_FindGlyphIndex(&f->f,c),a=0,b=0,x=0,y=0; if(!g||!stbtt_GetGlyphBox(&f->f,g,&a,&b,&x,&y)) return 0; int av,l; stbtt_GetGlyphHMetrics(&f->f,g,&av,&l); return (ancho?av:y)*stbtt_ScaleForMappingEmToPixels(&f->f,1000); }
static float ajuste(FTT* f){ static std::map<std::pair<FTT*,FTT*>,float> A; auto k=std::make_pair(f,fMods); auto i=A.find(k); if(i!=A.end()) return i->second; float a=altoDe(f,'H',false),b=altoDe(fMods,'H',false),c=altoDe(f,'n',true),d=altoDe(fMods,'n',true); float r=a>0&&b>0?a/b:1; if(c>0&&d>0) r=std::min(r,c/d*1.05f); return A[k]=r; }   // misma altura de mayusculas y sin salirse a lo ancho
static Letra& letra(FTT* f,int tam,int c){ auto k=std::make_tuple(original?nullptr:f,tam,c); auto i=letras.find(k); if(i!=letras.end()) return i->second; Letra l{}; float e=stbtt_ScaleForMappingEmToPixels(&f->f,(float)tam); int g=0; FTT* o=f; if(fMods&&!original&&fMods!=f&&(g=stbtt_FindGlyphIndex(&fMods->f,c))){ o=fMods; e=stbtt_ScaleForMappingEmToPixels(&o->f,(float)tam)*ajuste(f); } else g=stbtt_FindGlyphIndex(&f->f,c); if(!g) for(auto* t:ttf) if(t!=f&&stbtt_FindGlyphIndex(&t->f,c)){ o=t; g=stbtt_FindGlyphIndex(&t->f,c); e=stbtt_ScaleForMappingEmToPixels(&t->f,(float)tam); break; }
    int av,lsb; stbtt_GetGlyphHMetrics(&o->f,g,&av,&lsb); l.av=floorf(av*e+.5f); int x0,y0,x1,y1; stbtt_GetGlyphBitmapBox(&o->f,g,e,e,&x0,&y0,&x1,&y1); l.dx=x0; l.dy=y0; l.w=x1-x0; l.h=y1-y0; l.ok=true;
    if(l.w>0&&l.h>0){ if(aX+l.w+1>LA){ aX=1; aY+=aH+1; aH=0; } if(aY+l.h+1>LA){ vacia(); if(atlasMem) glFinish(); letras.clear(); aX=aY=1; aH=0; atlasV++; registro("[letras] hoja llena, empiezo otra\n"); } Bytes b((size_t)l.w*l.h),r((size_t)l.w*l.h*4,255); stbtt_MakeGlyphBitmap(&o->f,b.data(),l.w,l.h,l.w,e,e,g); for(size_t q=0;q<b.size();q++) r[q*4+3]=b[q]; l.x=aX; l.y=aY; if(atlasMem) for(int q=0;q<l.h;q++) memcpy(atlasMem+(size_t)(aY+q)*LA+aX,&r[(size_t)q*l.w*4],(size_t)l.w*4);   /* sitio nuevo: la grafica no lo lee aun. glTexSubImage2D copiaba la hoja entera (60 ms por letra) */
        else { glBindTexture(GL_TEXTURE_2D,atlas); glTexSubImage2D(GL_TEXTURE_2D,0,aX,aY,l.w,l.h,GL_RGBA,GL_UNSIGNED_BYTE,r.data()); } aX+=l.w+1; aH=std::max(aH,l.h); }
    return letras[k]=l; }
static void componeTexto(Obj* o,Renglones& R){ R.v.clear(); int vez=0; otra: uint32_t v0=atlasV; R.v.clear(); const Fuente* fu=o->fuente<(int)M.ccn.fuentes.size()?&M.ccn.fuentes[o->fuente]:nullptr; FTT* f=buscaFuente(!o->fNombre.empty()?utf8(o->fNombre):fu?utf8(fu->nombre):""); R.ver=atlasV; if(!f) return;
    int as,de,lg; stbtt_GetFontVMetrics(&f->f,&as,&de,&lg); int tam=o->alto?(o->alto*96+36)/72:fu?abs(fu->alto):13; if(!o->alto&&fu&&fu->alto>0){ float e=stbtt_ScaleForPixelHeight(&f->f,(float)tam),m=stbtt_ScaleForMappingEmToPixels(&f->f,1000); tam=(int)(e/m*1000+.5f); } float e=stbtt_ScaleForMappingEmToPixels(&f->f,(float)tam); int asc=(int)ceilf(as*e),alto=asc+(int)ceilf(-de*e);
    int s=rU16(&o->inf->prop[36]),fl=0; if(s){ const uint8_t* p=&o->inf->prop[s]; fl=rU16(p+rS32(p+16)+2); }
    struct Ren { size_t a,b; float w; }; std::vector<Ren> L; const U16& t=o->txt; size_t i=0; auto cjk=[](char16_t c){ return c>=0x2e80; };
    while(i<=t.size()){ size_t ini=i,corte=0; float w=0,wc=0; bool hay=false,fin=false; for(;;i++){ if(i>=t.size()){ L.push_back({ini,i,w}); i++; fin=true; break; } char16_t c=t[i]; if(c=='\r'||c=='\n'){ L.push_back({ini,i,w}); i+=c=='\r'&&i+1<t.size()&&t[i+1]=='\n'?2:1; break; } float a=letra(f,tam,c).av; if(c==' '||(cjk(c)&&i>ini)){ hay=true; corte=i; wc=w; } if(w+a>o->tw&&i>ini&&c!=' '){ if(hay&&corte>ini){ L.push_back({ini,corte,wc}); i=corte; if(t[i]==' ') i++; } else L.push_back({ini,i,w}); break; } w+=a; } if(fin) break; }
    R.alto=(int)L.size()*alto; float y=fl&8?(float)(o->th-R.alto):fl&4?floorf((o->th-R.alto)/2.f):0; if((fl&12)&&y<0) y=0; uint32_t co=o->color; Col c{(uint8_t)co,(uint8_t)(co>>8),(uint8_t)(co>>16),255};
    for(auto& l:L){ float x=fl&2?o->tw-l.w:fl&1?floorf((o->tw-l.w)/2):0; for(size_t k=l.a;k<l.b;k++){ Letra& g=letra(f,tam,t[k]); if(g.w>0&&t[k]>' '){ float X=x+g.dx,Y=y+asc+g.dy; std::vector<Vert> z; z.swap(vs); vs.swap(R.v); rect(X,Y,(float)g.w,(float)g.h,g.x/(float)LA,g.y/(float)LA,(g.x+g.w)/(float)LA,(g.y+g.h)/(float)LA,c); vs.swap(R.v); vs.swap(z); } x+=g.av; } y+=alto; }
    if(atlasV!=v0&&vez++<2) goto otra; R.ver=atlasV; }
void dibLetraMods(const std::string& r){ static std::map<std::string,FTT*> C; FTT* n=nullptr; if(!r.empty()){ auto i=C.find(r); if(i!=C.end()) n=i->second; else { FILE* a=fopen(r.c_str(),"rb"); if(a){ n=new FTT; fseek(a,0,SEEK_END); n->b.resize(ftell(a)); fseek(a,0,SEEK_SET); bool ok=fread(n->b.data(),1,n->b.size(),a)==n->b.size(); fclose(a); if(!ok||!stbtt_InitFont(&n->f,n->b.data(),stbtt_GetFontOffsetForIndex(n->b.data(),0))){ delete n; n=nullptr; } } if(!n) registro("[mods] no puedo abrir la letra %s\n",r.c_str()); C[r]=n; } } if(n==fMods) return; fMods=n; vacia(); letras.clear(); aX=aY=1; aH=0; atlasV++; }
// ---- letreros propios (menu MODS), en 960x544
void dibCaja(float x,float y,float w,float h,uint32_t c){ usa(blanca,P_BASE); uint32_t a=c>>24; rect(x,y,w,h,0,0,1,1,{(uint8_t)((c>>16&255)*a/255),(uint8_t)((c>>8&255)*a/255),(uint8_t)((c&255)*a/255),(uint8_t)a}); }
static void letrero(FTT* f,float x,float y,int alto,const char* t,uint32_t c){ int as,de,lg; stbtt_GetFontVMetrics(&f->f,&as,&de,&lg); float asc=floorf(as*stbtt_ScaleForMappingEmToPixels(&f->f,(float)alto)); for(char16_t k:u16(t)){ Letra g=letra(f,alto,k); if(g.w>0&&k>' '){ usa(atlas,P_BASE); rect(x+g.dx,y+asc+g.dy-alto*.1f,(float)g.w,(float)g.h,g.x/(float)LA,g.y/(float)LA,(g.x+g.w)/(float)LA,(g.y+g.h)/(float)LA,{(uint8_t)c,(uint8_t)(c>>8),(uint8_t)(c>>16),255}); } x+=g.av; } }
void dibLetrero(float x,float y,int alto,const char* t,uint32_t c){ if(ttf.empty()) return; FTT* f=ttf[0]; for(auto* q:ttf) if(stbtt_FindGlyphIndex(&q->f,0xed)){ f=q; break; } letrero(f,x,y,alto,t,c); }
// Titulos: la letra de adorno del propio juego (nukamiso), sin la que se elija en MODS
void dibTitulo(float x,float y,int alto,const char* t,uint32_t c){ if(ttf.empty()) return; auto i=porNombre.find("nukamiso2004"); bool o=original; original=true; for(int d=0;d<2;d++) letrero(i!=porNombre.end()?i->second:ttf[0],x+(d?0:2),y+(d?0:2),alto,t,d?c:0x101010); original=o; }
// Panel como el del inventario del juego: azul, con filo dorado
void dibMarco(float x,float y,float w,float h){ dibCaja(x,y,w,h,0xf0503818); dibCaja(x+2,y+2,w-4,h-4,0xffd8a838); dibCaja(x+4,y+4,w-8,h-8,0xff18283c); dibCaja(x+6,y+6,w-12,h-12,0xff163a5c); }
void dibImagen(int img,float x,float y,float w,float h){ const Tex* t=tex(img); if(!t) return; const Medida& m=M.ccn.medida(img); float a=w/m.w,b=h/m.h; usa(t->id,P_BASE); rect(x+t->rx*a,y+t->ry*b,t->rw*a,t->rh*b,(t->ux+.02f)/t->tw,(t->uy+.02f)/t->th,(t->ux+t->rw-.02f)/t->tw,(t->uy+t->rh-.02f)/t->th,{255,255,255,255}); }
static GLuint iconos; void dibIconos(const uint8_t* p){ vacia(); iconos=hazTex(512,256,p,false); tAct=0; } void dibIcono(int k,float x,float y,float s,int a){ usa(iconos,P_BASE); uint8_t v=(uint8_t)a; rect(x,y,s,s,(k%8*64+.5f)/512,(k/8*64+.5f)/256,(k%8*64+63.5f)/512,(k/8*64+63.5f)/256,{v,v,v,v}); }
// ---- piezas
int fxDe(const std::string& n){ static const char* N[]={"softlight.fx","lens.fx","depth.fx","flipx.fx"}; for(int i=0;i<4;i++) if(n==N[i]) return i+1; if(!n.empty()) registro("[efecto] desconocido '%s'\n",n.c_str()); return 0; }
static void imagen(int img,float x,float y,float ang,float ex,float ey,uint32_t tinta,int fxn,const float* fxp,uint32_t filtro){ bool bg=fxn==1||fxn==2; const Tex* t=tex(img,bg); if(!t) return; const Medida& m=M.ccn.medida(img); bool suma=tinta==9; Col c=color(filtro,suma); if(!(filtro>>24)) return;
    float ax=t->rx-(float)m.hx,ay=t->ry-(float)m.hy,bx=ax+t->rw,by=ay+t->rh; float X[4],Y[4]; if(ang==0&&ex==1&&ey==1){ X[0]=X[2]=x+ax; X[1]=X[3]=x+bx; Y[0]=Y[1]=y+ay; Y[2]=Y[3]=y+by; if(X[1]<=0||X[0]>=640||Y[2]<=0||Y[0]>=480) return; }
    else { float a=ang*3.14159265358979f/180,co=cosf(a),se=sinf(a); if(ang==90) co=0,se=1; else if(ang==180) co=-1,se=0; else if(ang==270) co=0,se=-1; for(int i=0;i<4;i++){ float dx=(i&1?bx:ax)*ex,dy=(i&2?by:ay)*ey; X[i]=x+dx*co+dy*se; Y[i]=y-dx*se+dy*co; } }
    const float e=t->hoja>=0?.02f:0; float u0=(t->ux+e)/t->tw,u1=(t->ux+t->rw-e)/t->tw,v0=(t->uy+e)/t->th,v1=(t->uy+t->rh-e)/t->th; if(fxn==4) std::swap(u0,u1); int p=tinta==2?P_INV:fxn==3?P_PROF:fxn==1?P_SUAVE:fxn==2?P_LENTE:P_BASE; GLuint g=bg?fondoActual():0; usa(t->id,p); if(fxn&&fxp){ upAct[0]=fxp[0]; upAct[1]=fxp[1]; } if(bg){ tBg=g; urAct[0]=(X[1]-X[0])/640; urAct[1]=(Y[2]-Y[0])/480; urAct[2]=X[0]/640; urAct[3]=Y[0]/480; }
    quad(X,Y,u0,v0,u1,v1,c); if(p>=P_PROF) vacia(); }
static void numeros(Obj* o,float ox,float oy,uint32_t fi){ int s=rU16(&o->inf->prop[36]); if(!s||(size_t)s+22>o->inf->prop.size()) return; const uint8_t* p=&o->inf->prop[s]; int tipo=rU16(p+14),n=rU16(p+20); double v=aDob(o->cnt);
    if(tipo==1){ char b[64]; if(o->cnt.t==2&&v!=floor(v)) snprintf(b,64,"%g",v); else snprintf(b,64,"%lld",(long long)v); float w=0,h=0; int im[64],k=0; for(char* c=b;*c&&k<64;c++){ int i=*c>='0'&&*c<='9'?*c-'0':*c=='-'?10:*c=='+'?11:*c=='.'?12:13; if(i>=n) continue; im[k]=rU16(p+22+2*i); const Medida& m=M.ccn.medida(im[k]); w+=m.w; h=std::max(h,(float)m.h); k++; }
        o->w=(int)w; o->h=(int)h; o->hx=o->w; o->hy=o->h; float x=ox-w,y=oy-h; for(int i=0;i<k;i++){ const Medida& m=M.ccn.medida(im[i]); imagen(im[i],x+m.hx,y+m.hy,0,1,1,o->tinta,0,nullptr,fi); x+=m.w; } }
    else if(tipo==2||tipo==3){ int W=rS32(p+4),H=rS32(p+8); double d=o->cmax-o->cmin; int a=d>0?(int)((v-o->cmin)*(tipo==3?W:H)/d):0; a=std::max(0,std::min(a,tipo==3?W:H)); uint32_t c=(size_t)s+34<=o->inf->prop.size()?rU32(p+30):0xffffff; Col k=color((fi&0xff000000)|(c&255)<<16|(c&0xff00)|(c>>16&255),o->tinta==9); usa(blanca,P_BASE); if(tipo==3) rect(ox,oy,(float)a,(float)H,0,0,1,1,k); else rect(ox,oy+H-a,(float)W,(float)a,0,0,1,1,k); } }
static void objeto(Obj* o,const CapaV& c){ float x=(float)(o->x-M.sx+c.dx*0),y=(float)(o->y-M.sy); uint32_t fi=o->filtro; switch(o->tipo){
    case 2: if(o->img>0||(o->pd&&!o->pd->img.empty())) imagen(o->img,x,y,o->ang,o->ex,o->ey,o->tinta,o->fxn,o->fxp,fi); return;
    case 3: { auto* r=(Renglones*)o->txtDib; if(!r){ r=new Renglones; o->txtDib=r; } if(o->txtCambia||r->ver!=atlasV){ componeTexto(o,*r); o->txtCambia=false; } if(r->v.empty()) return; usa(atlas,o->tinta==2?P_INV:P_BASE); Col k=color(fi,o->tinta==9); for(Vert v:r->v){ v.x+=x; v.y+=y; v.r=(uint8_t)(v.r*k.r/255); v.g=(uint8_t)(v.g*k.g/255); v.b=(uint8_t)(v.b*k.b/255); v.a=k.a; vs.push_back(v); } return; }
    case 7: numeros(o,x,y,fi); return;
    case 42: { auto* e=(ExtFoto*)o->ext; if(!e||!e->cargada||!hayFoto) return; usa(foto.t,P_BASE); rect(x-o->hx,y-o->hy,(float)o->w,(float)o->h,0,0,1,1,{255,255,255,255}); return; }
    case 43: { auto* e=(ExtOnda*)o->ext; if(!e||!e->modo) return; GLuint g=fondoActual(); usa(g,P_BASE); int W=o->w,H=o->h; float x0=x-o->hx,y0=y-o->hy; Col b{255,255,255,255}; bool fil=e->dir; int N=fil?H:W,L=fil?W:H; for(int i=0;i<N;i++){ double a=(e->des+i*(e->ondas*360.0/N))*0.017453292519943295; float l=(float)std::max(1,(int)(L+sin(a)*e->amp)),q=(L-l)/2; if(!fil) rect(x0+i,y0+q,1,l,(x0+i)/640,y0/480,(x0+i+1)/640,(y0+H)/480,b); else rect(x0+q,y0+i,l,1,x0/640,(y0+i)/480,(x0+W)/640,(y0+i+1)/480,b); } vacia(); return; } } }
// Las capas con efecto se dibujan en su lienzo ANTES de empezar el cuadro: salir del lienzo principal y volver a mitad borraba lo ya dibujado (Vita3K)
// y en una GPU por baldosas cada vuelta obliga a releerlo entero.
static bool capaAparte(const CapaV& c){ return c.vis&&(c.fxn||c.filtro!=0xffffffff); }
static std::vector<Lienzo> lienzoCapa; static std::vector<int> lienzoDe;
static void capaPega(int n){ CapaV& c=M.capas[n]; Lienzo& l=lienzoCapa[lienzoDe[n]]; int p=c.fxn==-2?P_INV:c.fxn==3?P_PROF:P_BASE; if(p!=P_BASE){ vacia(); upAct[0]=c.fxp[0]; upAct[1]=c.fxp[1]; } glUseProgram(pr[p].id); prAct=p; /* ya viene multiplicado por su alfa */ usa(l.t,p); rect(0,0,640,480,0,0,1,1,color(c.filtro,c.fxn==-9)); vacia(); }
static void capa(int n){ CapaV& c=M.capas[n]; if(!c.vis) return; int ox=c.flags&1?(int)((float)M.sx*c.cx):M.sx,oy=c.flags&2?(int)((float)M.sy*c.cy):M.sy; ox-=c.dx; oy-=c.dy;
    // lista propia por capa: recorrer los miles de fondos una vez por capa se notaba
    static std::vector<std::vector<int>> FC; static size_t nFC=0; static int esF=-1; if(esF!=M.nCuadro||M.vuelta<=1||nFC>M.fondos.size()||FC.size()!=M.capas.size()){ FC.assign(M.capas.size(),{}); nFC=0; esF=M.nCuadro; } for(;nFC<M.fondos.size();nFC++) if((size_t)M.fondos[nFC].capa<FC.size()) FC[M.fondos[nFC].capa].push_back((int)nFC);
    for(int iF:FC[n]){ auto& f=M.fondos[iF]; float x=(float)(f.x-ox),y=(float)(f.y-oy); if(!f.pegado&&(x>=640||y>=480||x+f.w<=0||y+f.h<=0)) continue; const Medida& m=M.ccn.medida(f.img); if(!f.mosaico){ imagen(f.img,f.pegado?x:x+m.hx,f.pegado?y:y+m.hy,f.ang,f.ex,f.ey,f.tinta,f.fxn,f.fxp,f.filtro); continue; }
        const Tex* t=tex(f.img); if(!t||!m.w||!m.h) continue; Col k=color(f.filtro,f.tinta==9); usa(t->id,f.tinta==2?P_INV:P_BASE); int i0=std::max(0,(int)floorf(-x/m.w)),j0=std::max(0,(int)floorf(-y/m.h)); for(int j=j0;j*m.h<f.h&&y+j*m.h<480;j++) for(int i=i0;i*m.w<f.w&&x+i*m.w<640;i++){ float a=x+i*m.w+t->rx,b=y+j*m.h+t->ry,w=std::min((float)t->rw,x+f.w-a),h=std::min((float)t->rh,y+f.h-b); if(w>0&&h>0) rect(a,b,w,h,(t->ux+.02f)/t->tw,(t->uy+.02f)/t->th,(t->ux+w-.02f)/t->tw,(t->uy+h-.02f)/t->th,k); } }
    for(Obj* o=c.atras;o;o=o->zDel) if(o->vis) objeto(o,c);
}
// ---- entradas del motor
void dibInicia(){
#ifndef __vita__
#define X(t,n) { p_##n=(t)SDL_GL_GetProcAddress(#n); if(!p_##n) registro("[gl] falta " #n "\n"); }
#undef glCreateShader
#undef glShaderSource
#undef glCompileShader
#undef glGetShaderiv
#undef glGetShaderInfoLog
#undef glCreateProgram
#undef glAttachShader
#undef glBindAttribLocation
#undef glLinkProgram
#undef glGetProgramiv
#undef glGetProgramInfoLog
#undef glUseProgram
#undef glGetUniformLocation
#undef glUniform1i
#undef glUniform1fv
#undef glUniform2fv
#undef glUniform3fv
#undef glUniform4fv
#undef glUniformMatrix4fv
#undef glVertexAttribPointer
#undef glEnableVertexAttribArray
#undef glDisableVertexAttribArray
#undef glVertexAttrib4f
#undef glGenBuffers
#undef glBindBuffer
#undef glBufferData
#undef glDeleteBuffers
#undef glGenFramebuffers
#undef glBindFramebuffer
#undef glFramebufferTexture2D
#undef glCheckFramebufferStatus
#undef glBlendFuncSeparate
#undef glActiveTexture
    GLX(X)
#undef X
#define glUseProgram p_glUseProgram
#define glEnableVertexAttribArray p_glEnableVertexAttribArray
#define glBindFramebuffer p_glBindFramebuffer
    pglCT=(PFNGLCOMPRESSEDTEXIMAGE2DPROC)SDL_GL_GetProcAddress("glCompressedTexImage2D"); pglCS=(PFNGLCOMPRESSEDTEXSUBIMAGE2DPROC)SDL_GL_GetProcAddress("glCompressedTexSubImage2D"); if(getenv("PR_TOPE")) TOPE=(size_t)atoi(getenv("PR_TOPE"))<<20; adelanta=getenv("PR_DXT")!=nullptr; imgAbre(adelanta);
#else
    imgAbre(true);
#endif
    glDisableClientState(GL_VERTEX_ARRAY); glDisableClientState(GL_TEXTURE_COORD_ARRAY); glDisableClientState(GL_COLOR_ARRAY); glDisable(GL_CULL_FACE); glDisable(GL_DEPTH_TEST); glEnable(GL_BLEND); glBlendFunc(GL_ONE,GL_ONE_MINUS_SRC_ALPHA);
    for(int i=0;i<P_N;i++) if(!enlaza(pr[i],VS,FS[i])) registro("[shader] el programa %d no compila\n",i); prAct=-1; for(int i=0;i<3;i++) glEnableVertexAttribArray(i);
    uint8_t b[64]; memset(b,255,64); blanca=hazTex(4,4,b,false); atlas=hazTex(LA,LA,Bytes((size_t)LA*LA*4,0).data(),false);
#ifdef __vita__
    // Las letras, en RAM: sobran mas de 90 MiB y la VRAM iba justa
    atlasMem=(uint32_t*)vglGetTexDataPointer(GL_TEXTURE_2D); if(void* r=vglAlloc(LA*LA*4,VGL_MEM_RAM)){ memset(r,0,LA*LA*4); void* v=atlasMem; sceGxmTextureSetData(vglGetGxmTexture(GL_TEXTURE_2D),r); vglOverloadTexDataPointer(GL_TEXTURE_2D,r); atlasMem=(uint32_t*)r; glFinish(); vglFree(v); }
#endif
    hazLienzo(esc[0],true); hazLienzo(esc[1],true); hazLienzo(foto,false); glBindFramebuffer(GL_FRAMEBUFFER,0);
    for(const char* f:{"font/cinecaption227.TTF","font/nukamiso_2004_beta08.ttf"}) dibCargaFuente(M.dirDatos+f); }
static std::vector<int> imagenesDe(){ std::vector<int> L; std::vector<bool> v(M.ccn.nImagenes()+1,false); auto p=[&](int i){ if(i>=0&&i<(int)v.size()&&!v[i]){ v[i]=true; L.push_back(i); } }; for(auto& f:M.fondos) p(f.img); for(Obj* o:M.hueco) if(o) p(o->img);
    auto de=[&](int oi){ InfoObj* f=oi>=0&&oi<(int)M.ccn.oi.size()?M.ccn.oi[oi]:nullptr; if(!f) return; if(f->imagen>=0) p(f->imagen); if(f->tipo==7){ int s=rU16(&f->prop[36]); if(s&&(size_t)s+22<=f->prop.size()&&rU16(&f->prop[s+14])==1) for(int i=0,n=rU16(&f->prop[s+20]);i<n&&(size_t)s+24+2*i<=f->prop.size();i++) p(rU16(&f->prop[s+22+2*i])); } for(auto* a:f->anim) if(a) for(auto& d:a->dir) for(int i:d.img) p(i); };
    for(Obj* o:M.hueco) if(o) de(o->oi); for(auto& i:M.cu.inst) de(i.oi); return L; }
static void barra(float k){ hacia(nullptr); glClearColor(0,0,0,1); glClear(GL_COLOR_BUFFER_BIT); usa(blanca,P_BASE); rect(280,268,400,8,0,0,1,1,{60,50,30,255}); rect(280,268,400*k,8,0,0,1,1,{230,180,60,255}); vacia(); plat::presentar(); }
// Al entrar en una escena se carga todo lo suyo (como el original); la primera vez ademas se prepara. Si ya esta casi todo (repetir la fase), no se toca
void dibEntra(){ int im; PiezaP pz;   // los lienzos de capa no se borran: borrar y crear framebuffers cuelga vitaGL (ver docs/ROADMAP.md)
    if(!adelanta){ return; } double t0=plat::segundos(); dondeVa=0x51; std::vector<int> L=imagenesDe(); int nu=imgNuevas(L); dondeVa=0x52; while(imgFaltan()) if(!imgLista(im,pz)) plat::duerme(1); std::vector<int> P; size_t area=0; for(int i:L) if(!texs.count(i)){ P.push_back(i); auto& m=M.ccn.medida(i); area+=(size_t)((m.w+3)&~3)*((m.h+3)&~3); }
    dondeVa=0x53; if(area>MH/2&&hojas.size()*MH+area>TOPE){ vacia(); glFinish(); while(!orden.empty()) sueltaUna(orden.front()); for(auto& h:hojas) limpiaHoja(h); texs.clear(); P=L; } std::stable_sort(P.begin(),P.end(),[](int a,int b){ return M.ccn.medida(a).h>M.ccn.medida(b).h; }); imgPide(P); int n=(int)P.size(),f,fuera=0; size_t bytes=0; double tb=t0+.3;
    while((f=imgFaltan())>0){ dondeVa=0x54; int k=0; for(;k<64&&imgLista(im,pz);k++){ bytes+=pz->px.size(); if(!texs.count(im)&&!mete(im,*pz,0,false)) fuera++; pz.reset(); } if(plat::segundos()>tb){ dondeVa=0x55; cuadroN++; barra(1-f/(float)std::max(1,n)); tb=plat::segundos()+.1; } else if(!k) plat::duerme(1); }
    dondeVa=0x56; if(nu) imgGuarda(); registro("[escena] %d imagenes, %d cargadas (%.1f MiB, %d preparadas ahora, %d no caben) en %.2f s; %d hojas\n",(int)L.size(),n,bytes/1048576.,nu,fuera,plat::segundos()-t0,(int)hojas.size()); if(fuera) registro("[VMEM-bound] la escena no cabe entera en %d MiB: %d imagenes se cargaran al verlas\n",(int)(TOPE>>20),fuera); }
void dibSuelta(Obj* o){ delete (Renglones*)o->txtDib; o->txtDib=nullptr; }
void dibPega(Obj* o){ if(o->img<=0) return; CapaV& c=M.capas[o->capa]; int ox=c.flags&1?(int)((float)M.sx*c.cx):M.sx,oy=c.flags&2?(int)((float)M.sy*c.cy):M.sy; Fondo f{}; f.img=o->img; f.x=o->x-M.sx+ox-c.dx; f.y=o->y-M.sy+oy-c.dy; f.w=o->w; f.h=o->h; f.capa=o->capa; f.tinta=o->tinta; f.filtro=o->filtro; f.fxn=o->fxn; f.ang=o->ang; f.ex=o->ex; f.ey=o->ey; f.pegado=true; if(M.fondos.size()<20000) M.fondos.push_back(f); }
void dibCaptura(int,int){ Lienzo* a=dest; GLuint t=esc[cual].t; hacia(&foto); glDisable(GL_BLEND); usa(t,P_BASE); rect(0,0,640,480,0,0,1,1,{255,255,255,255}); vacia(); glEnable(GL_BLEND); hacia(a); hayFoto=true; }
void dibCuadro(){ cuadroN++; nLlam=nVert=0; suelta();
    lienzoDe.assign(M.capas.size(),-1); { int k=0; for(int i=0;i<(int)M.capas.size();i++) if(capaAparte(M.capas[i])){ if(k==(int)lienzoCapa.size()){ Lienzo l{}; hazLienzo(l,false); lienzoCapa.push_back(l); } hacia(&lienzoCapa[k]); glClearColor(0,0,0,0); glClear(GL_COLOR_BUFFER_BIT); capa(i); lienzoDe[i]=k++; } }
    hacia(&esc[cual]); uint32_t f=M.cu.fondo; glClearColor((f&255)/255.f,(f>>8&255)/255.f,(f>>16&255)/255.f,1); glClear(GL_COLOR_BUFFER_BIT); for(int i=0;i<(int)M.capas.size();i++) if(lienzoDe[i]>=0) capaPega(i); else capa(i);
    hacia(nullptr); glClearColor(0,0,0,1); glClear(GL_COLOR_BUFFER_BIT); glDisable(GL_BLEND); usa(esc[cual].t,P_BASE); float w=640*544/480.f,h=544; if(mods.pantalla==1){ w=640; h=480; } else if(mods.pantalla==2) w=960; static int su=-1; if(su!=mods.suave){ su=mods.suave; for(auto& e:esc){ glBindTexture(GL_TEXTURE_2D,e.t); GLint q=su?GL_LINEAR:GL_NEAREST; glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,q); glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,q); } } rect((960-w)/2,(544-h)/2,w,h,0,0,1,1,{255,255,255,255}); vacia(); glEnable(GL_BLEND); }
#ifndef __vita__
static Bytes todo;   // PR_TODO=1: las fotos llevan tambien los menus propios
#endif
void dibRemata(double fps,double ms){ modsDibuja(fps,ms); vacia();
#ifndef __vita__
    if(getenv("PR_TODO")){ todo.resize(960*544*4); glReadPixels(0,0,960,544,GL_RGBA,GL_UNSIGNED_BYTE,todo.data()); }
#endif
}
std::string dibEstado(){ char b[260]; snprintf(b,260,"%d llamadas, %d vertices, %d texturas %.1f MiB (max %.1f), %d subidas (%d tarde) en %.1f ms",nLlam,nVert,(int)texs.size(),vram/1048576.,vramMax/1048576.,subidas,tarde,tSub*1000); subidas=tarde=0; tSub=0; return b; }
void dibFoto(const char* n){
#ifndef __vita__
    if(!todo.empty()){ Bytes g(todo.size()); for(int y=0;y<544;y++) memcpy(&g[(size_t)y*3840],&todo[(size_t)(543-y)*3840],3840); SDL_Surface* s=SDL_CreateRGBSurfaceFrom(g.data(),960,544,32,3840,0xff,0xff00,0xff0000,0); SDL_SaveBMP(s,n); SDL_FreeSurface(s); return; }
    glBindFramebuffer(GL_FRAMEBUFFER,esc[cual].f); Bytes p(640*480*4); glReadPixels(0,0,640,480,GL_RGBA,GL_UNSIGNED_BYTE,p.data()); glBindFramebuffer(GL_FRAMEBUFFER,0); SDL_Surface* s=SDL_CreateRGBSurfaceFrom(p.data(),640,480,32,2560,0xff,0xff00,0xff0000,0); SDL_SaveBMP(s,n); SDL_FreeSurface(s);
#else
    std::string s=n; s=s.substr(s.find_last_of("/")+1); plat::captura(s.c_str());
#endif
}
