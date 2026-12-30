#include <string.h>
void sub_140721b00(char *);
extern void *g_14180aec8;
void sub_1408b1870(char *p) {
    sub_140721b00(p);
    *(void **)(p + 0x14) = 0;
    *(int *)(p + 0x1c) = 0;
    *(void **)(p + 0x20) = 0;
    *(void **)(p + 0x28) = 0;
    *(void **)(p + 0x30) = g_14180aec8;
    *(unsigned char *)(p + 0x40) = 0;
    *(void **)(p + 0x38) = 0;
    memset(p + 0x10, 0, 4);
}
