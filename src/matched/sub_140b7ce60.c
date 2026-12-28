#include <intrin.h>
extern "C" void sub_140b7d4c0(void *, void *, void *);
__forceinline unsigned np(unsigned v) { unsigned long i; _BitScanReverse(&i, v | 1); return 1 << (i + 1); }
__forceinline unsigned fix(unsigned v) { if (!(v & (v - 1))) return v; return np(v); }
struct A {
    void *a, *b, *c, *d; unsigned align;
    A *sub_140b7ce60(void *p, unsigned al);
};
A *A::sub_140b7ce60(void *p, unsigned al)
{
    d = p; a = 0; b = 0; c = 0;
    sub_140b7d4c0(this, 0, 0);
    align = fix(al ? al : 0x10);
    return this;
}
