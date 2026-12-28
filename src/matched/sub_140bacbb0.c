#include <intrin.h>
extern "C" void sub_140badad0(void *);
extern "C" void sub_140b87b90(void *, unsigned);
inline const unsigned &mx(const unsigned &a, const unsigned &b) { return a < b ? b : a; }
inline const unsigned &mx2(const unsigned &a, const unsigned &b) { return b > a ? b : a; }
void sub_140bacbb0(char *s, unsigned n, unsigned a) {
    unsigned g = a - 1 > 0x6 ? a : 0x8;
    unsigned cap = mx2(g, mx2(*(unsigned *)(s + 0x24), n));
    if (cap & (cap - 1)) {
        unsigned long b;
        _BitScanReverse(&b, cap | 1);
        cap = 1 << (b + 1);
    }
    if ((!*(__int64 *)s && cap) || cap > *(unsigned *)(s + 0x20))
        sub_140badad0(s);
    if (g > *(unsigned *)(s + 0x28)) sub_140b87b90(s, g);
}
