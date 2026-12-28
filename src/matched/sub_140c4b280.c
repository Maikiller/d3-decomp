typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{s64 base; s64 max; int lim;} S;
typedef struct{u64 a; s64 p;} T;
int sub_140c4b280(S *s,T *t){ if(t->p){ s64 d=s->base-t->p; if(d>=s->lim) return 1; if(d>s->max) s->max=d; } return 0; }
