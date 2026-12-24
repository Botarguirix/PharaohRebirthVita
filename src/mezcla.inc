// Mezcla de un tramo seguido de muestras con interpolacion lineal. x: posicion en coma fija 32.32; g: volumen, que cambia dv por muestra; m: cuantas se piden.
// El que llama garantiza que x+paso*(m-1) no llega a la ultima muestra (hace falta la siguiente).
static const float F32=1/4294967296.f; static inline uint64_t fijo(double v){ return (uint64_t)(v*4294967296.0); }
static inline int cuantas(uint64_t x,uint64_t tope,uint64_t paso,int max){ if(x>=tope) return 0; uint64_t k=(tope-x+paso-1)/paso; return k<(uint64_t)max?(int)k:max; }
static void tramo(const int16_t* d,int ch,uint64_t& x,uint64_t paso,float& g,float dv,float* z,int m){ int i=0;
#ifdef __ARM_NEON
    if(m>=8){ const int m4=m&~3; uint32_t f0[4]; float g0[4]; for(int k=0;k<4;k++){ f0[k]=(uint32_t)(x+paso*k); g0[k]=g+dv*k; } uint32x4_t F=vld1q_u32(f0); const uint32x4_t dF=vdupq_n_u32((uint32_t)paso*4); float32x4_t G=vld1q_f32(g0); const float32x4_t dG=vdupq_n_f32(dv*4);
        for(;i<m4;i+=4,F=vaddq_u32(F,dF),G=vaddq_f32(G,dG)){ const float32x4_t f=vcvtq_n_f32_u32(F,32); float32x4x2_t Z=vld2q_f32(z+i*2); uint32_t k[4]; for(int j=0;j<4;j++){ k[j]=(uint32_t)(x>>32); x+=paso; }
            if(ch==1){ int32x2_t a=vdup_n_s32(0),b=a; a=vld1_lane_s32((const int32_t*)(d+k[0]),a,0); a=vld1_lane_s32((const int32_t*)(d+k[1]),a,1); b=vld1_lane_s32((const int32_t*)(d+k[2]),b,0); b=vld1_lane_s32((const int32_t*)(d+k[3]),b,1); const int16x4x2_t u=vuzp_s16(vreinterpret_s16_s32(a),vreinterpret_s16_s32(b));
                const float32x4_t A=vcvtq_f32_s32(vmovl_s16(u.val[0])),B=vcvtq_f32_s32(vmovl_s16(u.val[1])),r=vmulq_f32(vmlaq_f32(A,vsubq_f32(B,A),f),G); Z.val[0]=vaddq_f32(Z.val[0],r); Z.val[1]=vaddq_f32(Z.val[1],r); }
            else { const int32x2x2_t p=vuzp_s32(vreinterpret_s32_s16(vld1_s16(d+k[0]*2)),vreinterpret_s32_s16(vld1_s16(d+k[1]*2))),q=vuzp_s32(vreinterpret_s32_s16(vld1_s16(d+k[2]*2)),vreinterpret_s32_s16(vld1_s16(d+k[3]*2)));
                const int16x4x2_t u=vuzp_s16(vreinterpret_s16_s32(p.val[0]),vreinterpret_s16_s32(q.val[0])),v=vuzp_s16(vreinterpret_s16_s32(p.val[1]),vreinterpret_s16_s32(q.val[1]));
                for(int c=0;c<2;c++){ const float32x4_t A=vcvtq_f32_s32(vmovl_s16(u.val[c])),B=vcvtq_f32_s32(vmovl_s16(v.val[c])); Z.val[c]=vaddq_f32(Z.val[c],vmulq_f32(vmlaq_f32(A,vsubq_f32(B,A),f),G)); } }
            vst2q_f32(z+i*2,Z); } g+=dv*m4; }
#endif
    if(ch==1) for(;i<m;i++,x+=paso,g+=dv){ const int16_t* q=d+(uint32_t)(x>>32); const float a=q[0],r=(a+(q[1]-a)*((uint32_t)x*F32))*g; z[i*2]+=r; z[i*2+1]+=r; }
    else for(;i<m;i++,x+=paso,g+=dv){ const int16_t* q=d+(uint32_t)(x>>32)*2; const float f=(uint32_t)x*F32,a=q[0],b=q[1]; z[i*2]+=(a+(q[2]-a)*f)*g; z[i*2+1]+=(b+(q[3]-b)*f)*g; } }
static void aEnteros(const float* z,int16_t* o,int n){ int i=0;
#ifdef __ARM_NEON
    for(;i+8<=n;i+=8) vst1q_s16(o+i,vcombine_s16(vqmovn_s32(vcvtq_s32_f32(vmulq_n_f32(vld1q_f32(z+i),32767.f))),vqmovn_s32(vcvtq_s32_f32(vmulq_n_f32(vld1q_f32(z+i+4),32767.f)))));
#endif
    for(;i<n;i++){ float x=z[i]*32767; o[i]=(int16_t)(x>32767?32767:x<-32768?-32768:x); } }
