typedef unsigned __int64 u64;
typedef struct Bits Bits;
typedef struct { unsigned stride; int a; unsigned keybits; int b; unsigned char *used; Bits *bits; int c; unsigned cap; unsigned shift; int d; u64 mask; u64 flag; } T;
extern void *sub_140175460(u64);
extern Bits *sub_140145e80(void *, unsigned, unsigned char);
extern u64 sub_140149820(void *);
extern void sub_140156a10(Bits *, unsigned, unsigned, void *, unsigned);
extern u64 sub_14014ec40(void *, unsigned);
extern unsigned char sub_14015ec80(Bits *, unsigned, unsigned, void *, unsigned);
extern unsigned char sub_14015c2d0(void *, unsigned, u64);
unsigned char sub_140148bf0(T *t, void *key, unsigned val, void *ctx)
{
    u64 h, fp;
    unsigned i, start, stride;
    unsigned char tag;
    unsigned char *used;
    if (!t->bits) {
        void *m = sub_140175460(0x10);
        t->bits = m ? sub_140145e80(m, t->cap * t->stride, 0xff) : 0;
    }
    h = (sub_140149820(key) & t->mask) | t->flag;
    start = i = (unsigned)(h % t->cap);
    stride = t->stride;
    tag = (unsigned char)(h >> (t->shift - 8));
    fp = (t->mask >> 8) & h;
    used = t->used;
    while (used[i]) {
        unsigned v = 0;
        u64 k;
        sub_140156a10(t->bits, stride * i, t->keybits, &v, 4);
        k = sub_14014ec40(ctx, v);
        if (used[i] == tag && k == fp) return 0;
        i = (i + 1) % t->cap;
        if (i == start) return 0;
    }
    {
        unsigned v = val;
        if (sub_14015ec80(t->bits, stride * i, t->keybits, &v, 4)) {
            t->used[i] = tag;
            return sub_14015c2d0(ctx, v, fp) != 0;
        }
    }
    return 0;
}
