typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{char p[0x28]; __int64 k;} N;
N* sub_140314e40(N *a, N *b, N *c){ if(a->k>b->k){ if(b->k>c->k) return b; if(a->k>c->k) return c; return a; } if(a->k>c->k) return a; if(b->k>c->k) return c; return b; }
