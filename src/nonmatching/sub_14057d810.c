#include <string.h>
extern "C" {
void* sub_1401757a0(int, int, int, int);
void* sub_140175880(void*, int, unsigned __int64, int);
void sub_1401754a0(void*, void*, int);
void sub_1401756f0(void*, int);
}
__forceinline void* Grow(void* p, unsigned __int64 n)
{
    return p ? sub_140175880(p, 0, n, 4) : sub_1401757a0((int)n, 4, 0, 0);
}
struct H { float a[4]; double d; int e; };
struct V { float a[4]; double d; int e; int pad; void* data; int f; int cap; };
extern "C" V* sub_14057d810(V* d, V* s)
{
    int n = *(int*)s;
    unsigned bytes = n * 12;
    if (n > 0) {
        if (*(int*)d != n)
            d->data = Grow(d->data, bytes);
        sub_1401754a0(d->data, s->data, bytes);
    } else {
        sub_1401756f0(d->data, 0);
        d->data = 0;
    }
    memcpy(d, s, 0x1c);
    d->cap = bytes;
    return d;
}
