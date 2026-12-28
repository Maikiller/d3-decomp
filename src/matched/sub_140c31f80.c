typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
struct VT{u8 p[0x20]; int (*f)(void*,int*);};
typedef struct{u8 p[0x2e8]; struct VT *vt;} O;
typedef struct{u8 p[0x20]; O *o;} S;
int sub_140c31f80(S *s,int *r){ O *o=s->o; *r=0; if(o->vt->f) return o->vt->f(s,r); return 0; }
