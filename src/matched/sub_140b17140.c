#include <string.h>
extern "C" {
extern void *g_14180aec8;
void sub_140721b00(void *);
void sub_140b17140(char *p)
{
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(void **)(p + 0x48) = g_14180aec8;
    *(void **)(p + 0x50) = g_14180aec8;
    memset(p + 0x10, 0, 4);
}
}
