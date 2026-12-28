#include <string.h>
extern "C" { void sub_140721b00(char *); extern void *g_14180aec8; }
extern "C" void sub_140f422d0(char *p)
{
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(void **)(p + 0x18) = g_14180aec8;
    *(void **)(p + 0x20) = g_14180aec8;
    *(void **)(p + 0x28) = g_14180aec8;
    memset(p + 0x10, 0, 4);
}
