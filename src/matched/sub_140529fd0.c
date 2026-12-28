typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#pragma code_seg("aux")
static __forceinline u64 mix(u64 k){k^=k>>33;k*=0xff51afd7ed558ccdULL;k^=k>>33;k*=0xc4ceb9fe1a85ec53ULL;k^=k>>33;return k;}
typedef struct N{struct N*next;u64 key;}N; typedef struct{char p[0x58];u64 n;N**b;}M; typedef struct{char p[0x48];M*m;}A; typedef struct{u64 x;A*a;}S;
static __forceinline N* find(M*m,u64 k){N**pp,*p; if(!m->b) return 0; pp=&m->b[mix(k)&(m->n-1)]; p=*pp; while(p&&k!=p->key){pp=&p->next;p=p->next;} return *pp;}
#pragma code_seg()
int sub_140529fd0(S*s,u64*key){return find(s->a->m,*key)!=0;}
