typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned char u8;
__forceinline u64 mix(u64 k){ k^=k>>33; k*=0xff51afd7ed558ccdULL; k^=k>>33; k*=0xc4ceb9fe1a85ec53ULL; k^=k>>33; return k; }
__forceinline void hc(u64*s,u64 v){ *s ^= v + 0x9e3779b9 + (*s<<6) + (*s>>2); }
typedef struct{char p[0x18]; u32 a,b; u64 c; u32 d;}K;
u64 sub_1406bb140(void*u,K*k){ u64 s=0; hc(&s,mix(k->a)); hc(&s,mix(k->b)); hc(&s,mix(k->d)); hc(&s,mix(k->c)); return s; }
