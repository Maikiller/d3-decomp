typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define MN(a,b) ((a)<(b)?(a):(b))
#define MX(a,b) ((a)>(b)?(a):(b))
typedef struct{float a,b,c;}K; typedef struct{int n;char p[0x1c];K*k;}S; void sub_14057f3e0(S*s,float*mn,float*mx){int i; *(int*)mn=*(int*)&s->k[0].a; *(int*)mx=*(int*)&s->k[0].b; for(i=1;i<s->n;i++){*mn=MN((*(float*)((char*)s->k+(i64)i*12)),*mn);*mx=MX((*(float*)((char*)s->k+(i64)i*12+4)),*mx);}}
