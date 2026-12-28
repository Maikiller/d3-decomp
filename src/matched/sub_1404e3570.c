typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef struct{char p[0x54];u32 v;}G; extern G*g; typedef struct{char p[0x1dc];u32 c;}S; void f(S*s,u32 n){u32 v=g->v; u32 r=v+n; u32 c=s->c; if(c>v){ if(c<r) r=c;} s->c=r;} /* sub_1404e3570 */
