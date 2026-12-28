typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { int used, alloc, sign; u32 *dp; } mp;
int sub_140a49eb0(mp *a, mp *b){ int n; u32 *x, *y; if (a->used > b->used) return 1; if (a->used < b->used) return -1;
 x = a->dp + (a->used - 1); y = b->dp + (a->used - 1); for (n = 0; n < a->used; ++n, --x, --y) { if (*x > *y) return 1; if (*x < *y) return -1; } return 0; }
