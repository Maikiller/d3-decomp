typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef struct{char p[0xac];u32 a,b;}S; u32 sub_14059bc00(S*s,u32 n){u32 b=s->b; if(!b) return 0; return b*n/60+s->a;}
