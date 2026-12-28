typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef struct{char p[0xa4];u32 a,b;}S; u32 sub_14059bc30(S*s,u32 n){return n*s->b/60-s->a;}
