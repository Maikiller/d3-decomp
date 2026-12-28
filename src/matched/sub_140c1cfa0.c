typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
#include <xmmintrin.h>
typedef struct L{struct L *a,*b;} L;
static __inline void li(L *l){ l->a=l; l->b=l; }
typedef struct{u64 x,y;} V;
typedef struct{void *q0; int d8,dc,d10; L l18,l28; V v38,v48,v58,v68; u64 q78,q80,q88; int d90,d94;} S;
S *sub_140c1cfa0(S *s,void *a,int b,int c,int d,int e){
 s->dc=d; li(&s->l18); li(&s->l28);
 s->q0=a; s->d8=b; s->d10=c;
 _mm_storeu_ps((float*)&s->v38,_mm_setzero_ps()); _mm_storeu_ps((float*)&s->v48,_mm_setzero_ps()); _mm_storeu_ps((float*)&s->v58,_mm_setzero_ps()); _mm_storeu_ps((float*)&s->v68,_mm_setzero_ps());
 s->q78=0; s->q80=0; s->q88=0; s->d90=0; s->d94=e; return s; }
