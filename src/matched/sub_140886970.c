typedef unsigned __int64 u64; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { char p[0x48]; int f; char q[0x1c]; u64 v; char r[8]; } E;
u64*** sub_140886970(u64***r,E*a,E*e,u64**o){ for(;a!=e;++a){ if(a->f) **o=a->v; ++*o; } *r=o; return r; }
