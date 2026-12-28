typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { char*p; u64 n; u64 cap; char buf[16]; } Str;
Str* sub_1408869b0(Str*a){ a->n=0; a->p=a->buf; a->cap=0x800000000000000fULL; a->p[0]=0; return a; }
