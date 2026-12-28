#include <emmintrin.h>
struct E { __int64 a; bool f; char p[0x37]; unsigned k; unsigned __int64 k2; };
struct V { __m128i a, b, c, d, e; };
void sub_140bb72c0(V *first, V *last)
{
    for (V *i = first + 1; i != last; ++i) {
        V v = *i;
        V *h = i;
        while (h != first) {
            E *x = (E*)&v, *y = (E*)(h - 1);
            bool lt;
            if (x->f != y->f) lt = x->f;
            else lt = x->k < y->k || (x->k == y->k && x->k2 < y->k2);
            if (!lt) break;
            *h = h[-1];
            --h;
        }
        *h = v;
    }
}
