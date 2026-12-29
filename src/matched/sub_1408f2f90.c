#include <string.h>
extern void sub_140721b00(void *);
extern void *g_14180aec8;

void sub_1408f2f90(char *p) {
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(void **)(p + 0x18) = 0;
    *(short *)(p + 0x28) = 0;
    p[0x2a] = 0;
    *(void **)(p + 0x20) = g_14180aec8;
    memset(p + 0x10, 0, 4);
}
