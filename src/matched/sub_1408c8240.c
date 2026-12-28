typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned char u8;
#include <xmmintrin.h>
typedef struct { int x,y; } K;
typedef struct { float a[4]; } F4;
typedef struct N { struct N*next; u64 key; } N; typedef struct { u64 n; N** b; } M;
#pragma code_seg(".aux")
static __forceinline u64 mix(u64 k){ k^=k>>33; k*=0xff51afd7ed558ccdULL; k^=k>>33; k*=0xc4ceb9fe1a85ec53ULL; k^=k>>33; return k; }
static __forceinline N** find(M*m,u64 k,u64 h){ N**pp=&m->b[h&(m->n-1)]; N*n; for(n=*pp; n; n=*pp){ if(k==n->key) break; pp=&n->next; } return pp; }
#pragma code_seg()
u8 sub_1408c8240(char*a,int i,int x,int y,F4*o){ K k; M*m; k.x=x; k.y=y; m=(M*)(a+0x198+(__int64)i*0x60); if(m->b){ N**pp=find(m,*(u64*)&k,(u32)(k.x+k.y)); if(*pp){ *o=*(F4*)((char*)*pp+0x10); return 1; } } return 0; }
