typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { i64 k; u32 v; } E;
static __inline int lt(const E *a, const E *b)
{
    return a->k < b->k || (a->k <= b->k && a->v < b->v);
}
void sub_140143350(E *f, i64 hole, i64 bottom, E *val)
{
    i64 top = hole, idx = hole, max = (bottom - 1) >> 1, i;
    while (idx < max) {
        idx = 2 * idx + 2;
        if (lt(f + idx, f + idx - 1))
            --idx;
        f[hole].k = f[idx].k;
        f[hole].v = f[idx].v;
        hole = idx;
    }
    if (idx == max && !(bottom & 1)) {
        f[hole].k = f[bottom - 1].k;
        f[hole].v = f[bottom - 1].v;
        hole = bottom - 1;
    }
    for (i = (hole - 1) >> 1; top < hole && lt(f + i, val); i = (hole - 1) >> 1) {
        f[hole].k = f[i].k;
        f[hole].v = f[i].v;
        hole = i;
    }
    f[hole].k = val->k;
    f[hole].v = val->v;
}
