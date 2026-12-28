typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct{void*p; int v;}T;
T* sub_140664a00(T*f,T*l,T*o){ for(;f!=l;++f,++o){ o->p=f->p; o->v=f->v; } return o; }
