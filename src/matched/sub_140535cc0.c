typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#pragma code_seg("aux")
static __forceinline u64 mix(u64 k){k^=k>>33;k*=0xff51afd7ed558ccdULL;k^=k>>33;k*=0xc4ceb9fe1a85ec53ULL;k^=k>>33;return k;}
typedef struct N{struct N*next;u32 key;u64 val;}N; typedef struct{u64 x;u64 n;N**b;char p[0x4f0];u32 key;}S;
static __forceinline N* find(S*s,u32 k){N**pp,*p; if(!s->b) return 0; pp=&s->b[mix(k)&(s->n-1)]; p=*pp; while(p&&k!=p->key){pp=&p->next;p=p->next;} return *pp;}
#pragma code_seg()
u64 sub_140535cc0(S*s){N*n=find(s,s->key); return n?n->val:0;}
