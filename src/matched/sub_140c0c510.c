typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#pragma code_seg(".aux")
struct St { u32 a; u64 q[9]; __forceinline St() : a(0) { q[0]=0; q[1]=0; q[2]=0; q[3]=0; q[4]=0; q[5]=0; q[6]=0; q[7]=0; q[8]=0; } };
#pragma code_seg()
struct S { u64 v0; double d; u64 x10; u64 x18; u8 f; u64 x28; u64 x30; St st; };
void sub_140c0c510(S* s, double d, u64 x, u64 y){ s->d=d; s->st=St(); s->x10=x; s->x18=y; s->f=0; }
