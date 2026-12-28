typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
typedef struct { int a,b,c,d,e,f,g; } P;
P *sub_1404e7750(P *f, P *l, P *d)
{
    for (; f != l; ++f, ++d) {
        d->a = f->a; d->b = f->b; d->c = f->c; d->d = f->d;
        d->e = f->e; d->f = f->f; d->g = f->g;
    }
    return d;
}
