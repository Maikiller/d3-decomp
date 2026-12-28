typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct N{struct N*next; int key; u64 val;}N;
typedef struct{char p[0x328]; u64 cap; N**tab;}C;
#pragma code_seg(".aux")
static __forceinline u64 mix(u64 k){ k^=k>>33; k*=0xff51afd7ed558ccdULL; k^=k>>33; k*=0xc4ceb9fe1a85ec53ULL; k^=k>>33; return k; }
static __forceinline N* find(C*c,int k){ N**pp; N*n; if(!c->tab) return 0; pp=&c->tab[mix((u64)(i64)k)&(c->cap-1)]; for(n=*pp;n;n=n->next){ if(k==n->key) break; pp=&n->next; } return *pp; }
#pragma code_seg()
u64* sub_1406b0eb0(C*c,int k){ N*n=find(c,k); return n ? &n->val : 0; }
