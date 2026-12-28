typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{u64 a; int pad; int b;} S; S* sub_1402df3d0(S *s, u64 a, int *b){ s->a=a; s->b=*b; return s; }
