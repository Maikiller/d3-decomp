#include <string.h>
extern "C" { void sub_140721b00(char *); extern void *g_14180aec8; }
extern "C" void sub_140b16f30(char *p)
{
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(void **)(p + 0x18) = g_14180aec8;
    *(int *)(p + 0x28) = 0;
    *(void **)(p + 0x20) = 0;
    memset(p + 0x10, 0, 4);
}
