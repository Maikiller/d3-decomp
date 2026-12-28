typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
typedef struct { int a, b, c; } V3;
V3 *sub_140773210(V3 *d, V3 *s, int *o)
{
    *o = 0;
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
    return d;
}
