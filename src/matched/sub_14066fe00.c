typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct N{struct N*next; u64 key; void* val;}N;
typedef struct{char p[0x448]; u64 cap; N**tab;}C;
#pragma code_seg(".aux")
static __forceinline u64 mix(u64 k){ k^=k>>33; k*=0xff51afd7ed558ccdULL; k^=k>>33; k*=0xc4ceb9fe1a85ec53ULL; k^=k>>33; return k; }
static __forceinline N* find(C*c,u64 k){ N**pp; N*n; if(!c->tab) return 0; pp=&c->tab[mix((u64)k)&(c->cap-1)]; for(n=*pp;n;n=n->next){ if(k==n->key) break; pp=&n->next; } return *pp; }
#pragma code_seg()
void* sub_14066fe00(C*c,u64*k){ N*n=find(c,*k); if(n) return n->val; return 0; }
