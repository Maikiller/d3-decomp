typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u8 p[0xa78]; s64 q; u8 p2[0xa90-0xa78-8]; s64 q90; u8 p3[0xaa4-0xa98]; u32 fl;} S;
#pragma code_seg(".aux")
static __inline void sq(S *s,s64 v){ s->q=v; }
#pragma code_seg()
void sub_140c52f80(S *s,s64 v){ if(v>=0) s->fl|=0x40; else s->fl&=~0x40; sq(s,v<0?0:v); }
void sub_2(S *s,s64 v){ s->q90=v; }
