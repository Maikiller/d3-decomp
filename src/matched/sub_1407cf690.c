#include <xmmintrin.h>
struct O { char p[0x26]; short idx; };
struct E { float key; int pad; O *o; };
struct H { int p; int n; E *a; };
void sub_1407cf690(H *h, int i)
{
    for (;;) {
        E *a = h->a;
        int l = i * 2, j = l + 1, r = j + 1, n = h->n;
        E *cur = &a[i], *c;
        if (r < n) {
            E *x = &a[(__int64)l + 1], *y = &a[(__int64)l + 2];
            if (x->key < y->key) {
                c = 0;
                if (cur->key > x->key) c = x; else j = 0;
            } else {
                c = y;
                if (y->key >= cur->key) return;
                j = r;
            }
        } else {
            if (j >= n) return;
            c = &a[j];
            if (!(cur->key > c->key)) return;
        }
        if (!c) return;
        __m128 u = _mm_loadu_ps((float*)cur), v = _mm_loadu_ps((float*)c);
        _mm_storeu_ps((float*)c, u);
        _mm_storeu_ps((float*)cur, v);
        cur->o->idx = (short)i;
        i = j;
        c->o->idx = (short)j;
    }
}
