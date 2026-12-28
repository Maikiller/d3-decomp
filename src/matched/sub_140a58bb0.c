#include <string.h>
extern "C" { void sub_140721b00(char *); extern void *g_14180aec8; }
extern "C" void sub_140a58bb0(char *p)
{
    sub_140721b00(p);
    *(int *)(p + 0x34) = 0;
    *(void **)(p + 0x38) = g_14180aec8;
    *(void **)(p + 0x40) = g_14180aec8;
    *(void **)(p + 0x48) = g_14180aec8;
    memset(p + 0x30, 0, 4);
}
