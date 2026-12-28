typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
typedef struct V V; struct V{ u8 (**vt)(V*); };
u8 f(char*p){ V*o=*(V**)(p+0x40); if(o) return o->vt[1](o); return 0; }
