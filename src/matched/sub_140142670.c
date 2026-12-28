typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { i64 k, a, b; } E;
static __inline void sw(E *a, E *b)
{
    E t = *b;
    *b = *a;
    *a = t;
}
void sub_140142670(E *a, E *b, E *c)
{
    if (b->k < a->k)
        sw(a, b);
    if (c->k < b->k) {
        sw(b, c);
        if (b->k < a->k)
            sw(a, b);
    }
}

