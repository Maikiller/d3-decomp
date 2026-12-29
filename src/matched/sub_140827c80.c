#include <string.h>
void sub_140721b00(void *);
extern void *g_14180aec8;
void sub_140827c80(char *p) {
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(int *)(p + 0x48) = 0;
    p[0x4c] = 0;
    *(void **)(p + 0x68) = g_14180aec8;
    *(int *)(p + 0x70) = 0;
    memset(p + 0x10, 0, 4);
}
