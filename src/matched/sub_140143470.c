typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { i64 k, a, b; } E;
void sub_140143470(E *f, i64 hole, i64 bottom, E *val)
{
    i64 top = hole, idx = hole, max = (bottom - 1) >> 1, i;
    while (idx < max) {
        idx = 2 * idx + 2;
        if (f[idx].k < f[idx - 1].k)
            --idx;
        f[hole] = f[idx];
        hole = idx;
    }
    if (idx == max && !(bottom & 1)) {
        f[hole] = f[bottom - 1];
        hole = bottom - 1;
    }
    for (i = (hole - 1) >> 1; top < hole && f[i].k < val->k; i = (hole - 1) >> 1) {
        f[hole] = f[i];
        hole = i;
    }
    f[hole] = *val;
}
