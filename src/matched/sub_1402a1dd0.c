typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{u64 a; int pad; int b; u64 c;} S;
S* sub_1402a1dd0(S *s, u64 *a, u64 *c, int *b){ s->a=*a; s->b=*b; s->c=*c; return s; }
