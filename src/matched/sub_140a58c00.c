#include <string.h>
extern "C" {
extern void *g_14180aec8;
void sub_140721b00(void *);
void sub_140a58c00(char *p)
{
    sub_140721b00(p);
    *(int *)(p + 0x34) = 0;
    *(void **)(p + 0x38) = g_14180aec8;
    *(void **)(p + 0x40) = g_14180aec8;
    memset(p + 0x30, 0, 4);
}
}
