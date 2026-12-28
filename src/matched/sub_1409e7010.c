typedef unsigned long long u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u8 p[0x10]; u8 a[23]; } S;
void sub_1409e7010(S *s) { int i; for (i = 0; i < 23; i++) s->a[i] = 0; }
