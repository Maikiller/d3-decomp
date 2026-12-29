#include <string.h>
#pragma intrinsic(memset)
extern "C" void sub_140721b00(char *);
extern "C" void *g_14180aec8;
extern "C" void sub_140b16fe0(char *p)
{
    sub_140721b00(p);
    memset(p + 0x34, 0, 0xb);
    *(void **)(p + 0x40) = g_14180aec8;
    *(p + 0x3f) = 0;
    memset(p + 0x30, 0, 4);
}
