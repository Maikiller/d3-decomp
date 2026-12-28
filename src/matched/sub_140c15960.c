#include <intrin.h>
typedef unsigned __int64 u64;
extern const u64 c1, c2;
void sub_140c15960(u64 *h1, u64 *h2, const u64 *d, __int64 n)
{
    __int64 i;
    if (n > 0) {
        u64 a = c1, b = c2;
        for (i = n; i; --i) {
            u64 k2 = d[1], t;
            d += 2;
            t = _rotr64(a * d[-2], 33) * b ^ *h1;
            *h1 = (t << 27) | (t >> 37);
            *h1 = (*h1 + *h2) * 5 + 0x52dce729;
            t = _rotr64(b * k2, 31) * a ^ *h2;
            *h2 = (t << 31) | (t >> 33);
            *h2 = (*h2 + *h1) * 5 + 0x38495ab5;
        }
    }
}
