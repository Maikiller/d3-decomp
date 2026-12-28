#include <string.h>
extern "C" void sub_140970a50(void *);
extern "C" void sub_140af70a0(void *);
extern "C" void sub_14096f290(char *p)
{
    sub_140970a50(p);
    memset(p + 0x10, 0, 4);
    __int64 *u = (__int64 *)(p + 8);
    if (*u)
        sub_140af70a0(u);
}
