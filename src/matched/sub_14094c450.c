#include <string.h>
extern void sub_140721b00(void *);
extern void *g_14180aec8;

void sub_14094c450(char *p) {
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(int *)(p + 0x18) = 0;
    *(void **)(p + 0x20) = g_14180aec8;
    *(int *)(p + 0x1c) = 0;
    *(int *)(p + 0x48) = 0;
    *(void **)(p + 0x40) = 0;
    memset(p + 0x10, 0, 4);
}
