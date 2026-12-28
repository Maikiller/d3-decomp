typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct O O; struct VT{void (*d)(O*,int);}; struct O{struct VT* v; char p[56];};
void sub_140664850(O* a, O* b){ for(;a!=b;a++) a->v->d(a,0); }
