typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct O O; struct VT{void (*f)(O*, int);}; struct O{struct VT* v;};
struct S{char p[0x1c0]; O* o;};
void sub_140bd2fb0(struct S* s){ O* o=s->o; if(o){ o->v->f(o,0); s->o=0; } }
