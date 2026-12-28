typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u64 k, v, r[3]; } E;
typedef struct { char p[0x1b0]; E **map; u64 ms; u64 off; u64 size; } S;
u64 sub_1409fc790(S *s){ if (s->size == 0) return 0; return s->map[(s->off >> 3) & (s->ms - 1)][s->off & 7].v; }
