/* 0x140adbb00 */
/* zz[]: dead array on purpose, reproduces the unused "sub rsp,0x18" of the original */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct N{struct N*p,*r,*l;int key;int pad;double v;}N;
double sub_140adbb00(N**t,int k,double def){ u32 zz[4]={0xf}; N*n=*t; N*r=(N*)t; while(n){ if(n->key>=k){ r=n; n=n->r; } else n=n->l; } if(r!=(N*)t && k>=r->key && !(((u8*)r)[0x2a]&zz[0])) return r->v; return def; }
