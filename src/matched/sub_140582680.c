typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef struct{int v[8];int key;}E; typedef struct{char p[0x14];u32 n;u64 x;E*e;}T; typedef struct{int f;char p[0x24];}R; typedef struct{char p[0x28];R*r;}S; int sub_140582680(S*s,T*t,int k){u32 i; for(i=0;i<t->n;i++) if(t->e[i].key==k&&s->r[i].f) return 1; return 0;}
