typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
typedef struct { u64 a; u8 b; } K; u8 sub_140c0eab0(K* x, K* y){ return x->a==y->a && x->b==y->b; }
