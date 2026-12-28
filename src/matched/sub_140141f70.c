typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u64 k, v; } E;
static __inline void sw(E *a, E *b)
{
    E t = *b;
    *b = *a;
    *a = t;
}
static __inline void med3(E *a, E *b, E *c)
{
    if (b->k < a->k)
        sw(a, b);
    if (c->k < b->k) {
        sw(b, c);
        if (b->k < a->k)
            sw(a, b);
    }
}
void sub_140141f70(E *f, E *m, E *l)
{
    i64 n = l - f;
    if (40 < n) {
        i64 step = (n + 1) >> 3;
        i64 two = step << 1;
        med3(f, f + step, f + two);
        med3(m - step, m, m + step);
        med3(l - two, l - step, l);
        med3(f + step, m, l - step);
    } else
        med3(f, m, l);
}

