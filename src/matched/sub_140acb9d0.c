#include <string.h>
void sub_140721b00(char *);
extern void *g_14180aec8;
void sub_140acb9d0(char *p) {
    sub_140721b00(p);
    *(int *)(p + 0x34) = 0;
    *(void **)(p + 0x38) = g_14180aec8;
    *(char *)(p + 0x40) = 0;
    *(int *)(p + 0x44) = 0;
    memset(p + 0x30, 0, 4);
}
