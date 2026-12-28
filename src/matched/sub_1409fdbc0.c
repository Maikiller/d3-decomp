typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct S { void (*now)(s64*, void*); char p0[8]; char clk[0x10]; s64 a20, a28; u8 on; s64 t38, t40, t48; } S;
void sub_1409fdbc0(S *s){ s64 t; s->now(&t, s->clk); s->t48 = s->a20 + t; }
