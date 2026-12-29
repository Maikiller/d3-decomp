#include <string.h>
extern void sub_140721b00(void *);
extern void *g_14180aec8;
void sub_1409e24c0(char *p)
{
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(int *)(p + 0x4c) = 0;
    *(void **)(p + 0x18) = g_14180aec8;
    *(short *)(p + 0x50) = 0;
    *(int *)(p + 0x84) = 0;
    memset(p + 0x10, 0, 4);
}
