typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct N { struct N*next; u32 key; } N; typedef struct { u64 n; N** b; } M;
#pragma code_seg(".aux")
static __forceinline u64 mix(u64 k){ k^=k>>33; k*=0xff51afd7ed558ccdULL; k^=k>>33; k*=0xc4ceb9fe1a85ec53ULL; k^=k>>33; return k; }
static __forceinline N** find(M*m,u32 k,u64 h){ N**pp=&m->b[h&(m->n-1)]; N*n; for(n=*pp; n; n=*pp){ if(k==n->key) break; pp=&n->next; } return pp; }
#pragma code_seg()
u64 sub_1408c4e90(char*a,u32 k){ M*m=(M*)(a+0x88); if(m->b){ N**pp=find(m,k,mix(k)); if(*pp) return *(u64*)((char*)*pp+0x10); } return 0; }
