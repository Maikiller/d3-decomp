typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct { char p[0x10]; int z; int q; } E; typedef struct { E* d; char p[0xc]; int f; int g; int c; } T;
void sub_14039bbf0(T* t) { int n=t->f ? 7 : 0x1b; int i; for(i=0;i<n;i++) t->d[i].z=0; t->c=0; }
