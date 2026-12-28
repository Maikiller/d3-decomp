struct B { char *sub_14017dce0(); int sub_14017dcd0(const char *); };
extern "C" char g_140fc6ead[];
extern "C" __declspec(dllimport) int atoi(const char *);
#include <intrin.h>
struct D { char pad[0x60]; int bit; };
extern "C" int sub_140187b70(void *a, D *d, void *c, unsigned int *out, B *s)
{
    int r = atoi(s->sub_14017dce0());
    long m = *out;
    long bit = d->bit;
    if (r)
        _bittestandset(&m, bit);
    else
        _bittestandreset(&m, bit);
    *out = m;
    return s->sub_14017dcd0(g_140fc6ead) == 0;
}
