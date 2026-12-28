typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct O O; typedef struct { void (*dtor)(O*,int); } V; struct O { V *v; char p[0x38-8]; };
void sub_140298cb0(O *f, O *l){ for(;f!=l;++f) f->v->dtor(f,0); }
