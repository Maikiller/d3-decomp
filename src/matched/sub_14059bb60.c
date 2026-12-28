typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef struct{char p[0x94];u32 a;int m;u32 c,d;}S; int sub_14059bb60(S*s,int x){u32 a=s->a; int r=a-x; u32 c=s->c; if(c||s->d){u32 d=s->d; if(a>d) r+=(d-c)*s->m;} return r;}
