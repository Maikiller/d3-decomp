typedef unsigned long long u64; typedef long long s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u64 a,b; } E;
E *sub_140a5f310(E *f, E *l, E *d){ for (; f != l; ++f, ++d) { d->a = f->a; d->b = f->b; f->a = 0; f->b = 0; } return d; }
