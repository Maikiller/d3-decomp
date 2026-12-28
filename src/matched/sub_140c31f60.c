typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
struct VT{u8 p[0x10]; void (*f)(void*,void*);};
typedef struct{u8 p[0x2e8]; struct VT *vt;} O;
typedef struct{u8 p[0x20]; O *o;} S;
void sub_140c31f60(S *s,void *b){ if(s->o->vt->f) s->o->vt->f(s,b); }
