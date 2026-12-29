#include <string.h>
extern void sub_140721b00(void*);
extern void* g_14180aec8;

void sub_1409bacf0(void *p)
{
    sub_140721b00(p);
    *(int *)((char *)p + 0x14) = 0;
    *(void * *)((char *)p + 0x18) = g_14180aec8;
    *(void * *)((char *)p + 0x20) = 0;
    *(void * *)((char *)p + 0x28) = 0;
    memset((char *)p + 0x10, 0, 4);
}
