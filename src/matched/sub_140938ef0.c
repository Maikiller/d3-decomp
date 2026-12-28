#include <string.h>
extern "C" void sub_14094cca0(void *);
extern "C" void sub_140af70a0(void *);
extern "C" void sub_140938ef0(char *p)
{
    sub_14094cca0(p);
    memset(p + 0x10, 0, 4);
    __int64 *u = (__int64 *)(p + 8);
    if (*u)
        sub_140af70a0(u);
}
