#include <string.h>
extern void *g_14180aec8;
void sub_140721b00(void *);

void sub_140f42320(char *p) {
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(void **)(p + 0x18) = g_14180aec8;
    *(char *)(p + 0x20) = 1;
    memset(p + 0x10, 0, 4);
}
