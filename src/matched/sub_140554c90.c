typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef struct{char p[0x120];u64*a;u64 n;}S;
u32 sub_140554c90(S*s,u64 v){u32 i; for(i=0;i<s->n;i++) if(v==s->a[i]) return i; return -1;}
