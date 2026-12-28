#include <string.h>
extern "C" { void sub_140721b00(char *); extern void *g_14180aec8; }
extern "C" void sub_140874320(char *p)
{
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(void **)(p + 0x68) = g_14180aec8;
    *(int *)(p + 0x78) = 0;
    *(void **)(p + 0x70) = 0;
    memset(p + 0x10, 0, 4);
}
