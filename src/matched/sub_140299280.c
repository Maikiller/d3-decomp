typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct O O; typedef struct { void (*del)(O*,int); } V; struct O { V *v; };
void sub_140299280(O **p){ O *o=*p; if(o) o->v->del(o,1); }
