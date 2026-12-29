struct Str { char *p; unsigned __int64 n; };
extern "C" Str *g_14180aec8;
extern "C" void sub_140b0a7d0(void *);
extern "C" void sub_140523580(void *);
extern "C" void sub_140af70a0(void *);
#include <string.h>
__forceinline bool has(char *p, unsigned m) { return (*(unsigned *)(p + 0x10) & m) != 0; }
extern "C" void sub_140b0a760(char *p)
{
    if (*(unsigned *)(p + 0x10) & 0x5) {
        if (has(p, 0x1)) {
            Str *s = *(Str **)(p + 0x18);
            if (s != g_14180aec8) {
                *s->p = 0;
                s->n = 0;
            }
        }
        if (has(p, 0x4)) {
            void *m = *(void **)(p + 0x38);
            if (m)
                sub_140b0a7d0(m);
        }
    }
    sub_140523580(p + 0x20);
    memset(p + 0x10, 0, 4);
    void **u = (void **)(p + 0x8);
    if (*u)
        sub_140af70a0(u);
}
