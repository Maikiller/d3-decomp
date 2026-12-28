typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { int used, alloc, sign; u32 *dp; } mp;
void sub_140a4b400(mp *a, u32 *r){ *r = 0x10000000 - a->dp[0]; }
