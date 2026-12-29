#include <string.h>
typedef unsigned __int64 u64;
struct Alloc {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void *alloc(u64, int);
};
struct Arr { unsigned *ids; void *a; void *b; Alloc *al; int n, used, m; };
extern "C" void sub_140b87130(Arr *s, int n, unsigned m)
{
    if (n) {
        s->ids = (unsigned *)s->al->alloc((u64)(unsigned)n << 2, 0x10);
        for (unsigned i = 0; i < (unsigned)n; i++)
            s->ids[i] = 0xffffffff;
    }
    if (m) {
        s->a = s->al->alloc((u64)m * 24, 0x10);
        s->b = s->al->alloc((u64)m * 4, 0x10);
    }
    s->n = n;
    s->m = m;
    s->used = 0;
}
