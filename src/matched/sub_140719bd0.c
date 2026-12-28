/* 0x140719bd0 */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{const char*p;u64 n;}V;
static __inline u64 ff(V a,V b,u64 pos){ if(pos<=a.n){ if(!b.n) return pos; for(;pos<a.n;++pos){ u64 i; for(i=0;i<b.n;i++) if(a.p[pos]==b.p[i]) return pos; } } return (u64)-1; }
u64 sub_140719bd0(const char*s,u64 n,const char*set,u64 pos,u64 cnt){ V a,b; a.p=s;a.n=n;b.p=set;b.n=cnt; return ff(a,b,pos); }
