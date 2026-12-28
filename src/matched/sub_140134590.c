typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
typedef struct{u64 a,b;}P; P* f(char*s,P*r){ r->a=*(u64*)(s+0x58); r->b=*(u64*)(s+0x60); return r;}
