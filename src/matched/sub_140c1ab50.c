typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u64 a; char *b; char *p; u64 cap;} S;
u64 sub_140c1ab50(S *s){ u64 n=s->p-s->b; if(n>=s->cap){ s->p=s->b+(s->cap-1); n=s->cap-1; } *s->p=0; return n; }
