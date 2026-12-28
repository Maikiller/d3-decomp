typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
struct VT{u8 p[0x48]; void *(*f)(void*,void*,void*);};
typedef struct{u8 p[0x2e8]; struct VT *vt;} O;
void *sub_140c31d40(void *a,O *o,void *c){ if(o && o->vt->f) return o->vt->f(a,o,c); return 0; }
