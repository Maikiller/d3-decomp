typedef unsigned __int64 u64;
typedef struct Bits Bits;
typedef struct {
    int *begin; int *end; char p0[8]; unsigned stride;
    unsigned o0, o1, o2, o3; unsigned p1[2]; unsigned b0, b1, b2, b3; char p2[0x30]; Bits *bits; unsigned n;
} T;
typedef struct { char a[8]; char b[8]; char c[8]; int key; } E;
extern void *sub_140175460(u64);
extern Bits *sub_140145e80(void *, unsigned, int);
extern unsigned char sub_14015ec80(Bits *, unsigned, unsigned, void *, unsigned);
unsigned char sub_1401546a0(T *t, unsigned i, E *e)
{
    unsigned base, idx;
    u64 count, k;
    if (!t->bits) {
        void *m = sub_140175460(0x10);
        t->bits = m ? sub_140145e80(m, t->n * t->stride, 0) : 0;
    }
    base = i * t->stride;
    if (!sub_14015ec80(t->bits, base + t->o0, t->b0, e, 8)) return 0;
    if (!sub_14015ec80(t->bits, base + t->o1, t->b1, e->c, 8)) return 0;
    if (!sub_14015ec80(t->bits, base + t->o2, t->b2, e->b, 8)) return 0;
    count = t->end - t->begin;
    if (count > 1) {
        idx = 0;
        for (k = 0; k < count; k = ++idx)
            if (t->begin[k] == e->key) break;
        if (idx == count) return 0;
        return sub_14015ec80(t->bits, base + t->o3, t->b3, &idx, 4) != 0;
    }
    return 1;
}
