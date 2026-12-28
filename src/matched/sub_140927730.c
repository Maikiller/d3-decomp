typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct V { struct VT *vt; } V;
struct VT { void *a, *b; int (*c)(V*, u64, u64, u64*); };
typedef struct { u8 p0[0x28]; u64 base; u64 end; u64 p1; u64 pos; V *o; } S;
int sub_140927730(S *t){ u64 got; u64 p = t->pos; u64 n = t->end - p; int (*fn)(V*,u64,u64,u64*); int r; V *o = t->o; got=0; fn = o->vt->c; r = fn(o, t->base+p, n, &got); if(r) return r; t->pos+=got; return 0; }
