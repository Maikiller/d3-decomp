#include <string.h>
void sub_140721b00(char *);
extern void *g_14180aec8;
void sub_1409a39b0(char *p) {
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(void **)(p + 0x18) = 0;
    *(void **)(p + 0x38) = 0;
    *(void **)(p + 0x40) = g_14180aec8;
    *(void **)(p + 0x48) = g_14180aec8;
    memset(p + 0x10, 0, 4);
}
