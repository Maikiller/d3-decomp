#include <string.h>
extern void sub_140176e10(void *, unsigned __int64);
struct S { char *p; unsigned __int64 len; unsigned __int64 cap; char buf[16];
  S(const char *src, unsigned __int64 n) : p(buf), len(0), cap(0x800000000000000fULL) {
    *p = 0;
    sub_140176e10(this, n);
    if (n) memcpy(p, src, n);
    p[n] = 0;
    len = n;
  }
};
inline void *operator new(unsigned __int64, void *p) { return p; }
void sub_14017b820(S *s, const char *src, unsigned __int64 n)
{
    __assume(s != 0);
    ::new ((void*)s) S(src, n);
}
