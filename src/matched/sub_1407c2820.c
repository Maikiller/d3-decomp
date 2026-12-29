#include <string.h>
extern void sub_140721b00(void*);
extern void* g_14180aec8;

void sub_1407c2820(void *p)
{
    sub_140721b00(p);
    *(int *)((char *)p + 0x14) = 0;
    *(void * *)((char *)p + 0x18) = 0;
    *(int *)((char *)p + 0x28) = 0;
    *(void * *)((char *)p + 0x20) = g_14180aec8;
    *(int *)((char *)p + 0x2c) = 0;
    memset((char *)p + 0x10, 0, 4);
}
