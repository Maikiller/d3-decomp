#include <string.h>
#pragma optimize("s", on)
extern void* sub_140252720(int,int);

void * sub_140dc4a70(void *p)
{
    memset(p, 0, 0x28);
    return *(void **)((char *)p + 0x20) = sub_140252720(1, 0x1670);
}
