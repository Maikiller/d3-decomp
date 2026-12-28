typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef struct{int v[8];int key;}E; typedef struct{char p[0x14];u32 n;u64 x;E*e;}T; typedef struct{int a,b;char p[0x78];}R; typedef struct{u64 x;R*r;}S;
int sub_1405825f0(S*s,T*t,int k){u32 i; for(i=0;i<t->n;i++) if(t->e[i].key==k) return s->r[i].b; return -1;}
