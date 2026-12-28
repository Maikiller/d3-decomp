typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef struct N { struct N*next; u64 key; } N; typedef struct { u64 n; N** b; } M;
#pragma code_seg(".aux")
static __forceinline u64 mix(u64 k){ k^=k>>33; k*=0xff51afd7ed558ccdULL; k^=k>>33; k*=0xc4ceb9fe1a85ec53ULL; k^=k>>33; return k; }
static __forceinline u64 cnt(M*m,u64 k){ u64 c=0; N**b=m->b; if(b){ N*n; for(n=b[mix(k)&(m->n-1)]; n; n=n->next) if(k==n->key){c=1;break;} } return c; }
#pragma code_seg()
int sub_1404f1c50(char*a,u64 k){ return cnt((M*)(a+0x58),k)!=0; }
