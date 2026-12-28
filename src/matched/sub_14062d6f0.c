typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct{char p0[0x28]; int v;}O; typedef struct{char p[0x9f8]; O*a,*b,*c;}C;
int sub_14062d6f0(C*c){ if(c->a) return c->a->v; if(c->b) return c->b->v; if(c->c) return c->c->v; return 0; }
