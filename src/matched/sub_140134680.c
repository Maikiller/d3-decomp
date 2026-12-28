typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
typedef struct{ union{char buf[16]; char*ptr;}u; u64 size; u64 res;}Str;
typedef struct{u64 a,b;}P;
static __inline char* C(Str*s){ return s->res>0xf ? s->u.ptr : s->u.buf; }
#define C(s) ((s)->res>0xf ? (s)->u.ptr : (s)->u.buf)
P* f(char*s,P*r){ char*b=C((Str*)(s+0x30)); char*a=C((Str*)(s+0x10)); r->a=(u64)a; r->b=(u64)b; return r; }
