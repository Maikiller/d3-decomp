typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct O O; struct VT{void* a; u8 (*f)(O*,void*,int);}; struct O{struct VT* v;}; struct S{O* o; char p[0x34b5-8]; u8 b;};
void sub_140e9a140(struct S* s,u8 v){ if(s->b && s->o->v->f(s->o,&v,1)) s->b=1; else s->b=0; }
