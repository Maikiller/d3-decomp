typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { int used, alloc, sign; u32 *dp; } mp;
int sub_140a4b170(mp *n, u32 *rho){ u32 x, b = n->dp[0]; if ((b & 1) == 0) return -3; x = (((b + 2) & 4) << 1) + b; x *= 2 - b * x; x *= 2 - b * x; x *= 2 - b * x; *rho = (u32)((((u64)1 << 28) - x) & 0xfffffff); return 0; }
