typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct { char p[0x10]; int k; int q; } E;
int sub_14039bbd0(E** p, int i) { return (*p)[i].k==0; }
