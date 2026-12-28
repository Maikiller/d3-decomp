typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct O O; struct VT{void (*d)(O*,int);}; struct O{struct VT* v; void (*f)(O*); u8 b;};
void sub_1407299f0(O* o){ u8 b=o->b; o->f(o); if(b) o->v->d(o,1); }
