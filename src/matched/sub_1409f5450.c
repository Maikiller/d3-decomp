typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u64 a,b; } R;
R *sub_1409f5450(R *d, R *s){ d->a = s->a; d->b = s->b; return d; }
