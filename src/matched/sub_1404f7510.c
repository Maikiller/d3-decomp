#include <string.h>
#pragma intrinsic(memset)
extern void sub_140175490(void *, int);
void sub_1404f7510(void *a, char *p)
{
    sub_140175490(p, 0xc8);
    memset(p + 0x94, 0, 8);
}
