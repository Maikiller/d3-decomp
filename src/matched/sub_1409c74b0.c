typedef unsigned long long u64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u8 p[0x10]; u64 a; u8 b, c; } S;
void sub_1409c74b0(S *s) { s->a = 0; s->b = 0; s->c = 0; }
