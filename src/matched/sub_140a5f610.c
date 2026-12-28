typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u64 a,b; } P; typedef struct { P p; u64 c; } T;
T *sub_140a5f610(T *d, P *p, u64 *c){ d->p = *p; d->c = *c; return d; }
