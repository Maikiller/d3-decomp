typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { int used, alloc, sign; u32 *dp; } mp;
int sub_140a470e0(mp *a){ int r; u32 q; if (a->used == 0) return 0; r = (a->used - 1) * 28; q = a->dp[a->used - 1]; while (q > 0) { ++r; q >>= 1; } return r; }
