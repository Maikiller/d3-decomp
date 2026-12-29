#include <string.h>
extern void sub_140721b00(void *);
extern void *g_14180aec8;

void sub_140959030(char *p) {
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(int *)(p + 0x20) = 0;
    *(void **)(p + 0x18) = g_14180aec8;
    p[0x24] = 0;
    *(void **)(p + 0x28) = 0;
    memset(p + 0x10, 0, 4);
}
