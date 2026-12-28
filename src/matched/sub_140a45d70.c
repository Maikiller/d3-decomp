typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
#include <intrin.h>
void sub_140a45d70(int *r, int leaf, int sub){ __cpuidex(r, leaf, sub); }
