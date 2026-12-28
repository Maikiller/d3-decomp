typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct S { void (*now)(s64*, void*); char p0[8]; char clk[0x10]; s64 a20, a28; u8 on; s64 t38, t40, t48; } S;
typedef struct { s64 v; } TM;
int sub_1409fdae0(S *s){ TM t; if (s->on) { s->now(&t.v, s->clk); if (s->t38 < t.v) { s->t38 = t.v + s->a20; return 1; } if (s->t40 != 0) return (s->t40 < t.v) ? 2 : 0; } return 0; }
