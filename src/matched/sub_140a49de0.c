typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { int used, alloc, sign; u32 *dp; } mp;
void sub_140a49de0(mp *a){ while (a->used > 0 && a->dp[a->used - 1] == 0) --(a->used); if (a->used == 0) a->sign = 0; }
