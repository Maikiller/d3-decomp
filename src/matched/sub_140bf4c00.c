typedef unsigned char u8; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { float f[4]; } V;
typedef struct { void* a; V b; void* c; V d,e,f; u64 g,h,i; } S;
S* sub_140bf4c00(S* s, void* a, V* b, void* c, V* d, V* e, V* h){ s->a=a; s->b=*b; s->c=c; s->d=*d; s->e=*e; s->f=*h; s->g=0; s->h=0; s->i=0; return s; }
