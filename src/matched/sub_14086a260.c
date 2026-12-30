#include <string.h>
extern "C" void sub_140721b00(void *);
extern "C" void *g_14180aec8;
extern "C" void sub_14086a260(char *p) {
    sub_140721b00(p);
    *(int *)(p + 0x28) = 2;
    *(int *)(p + 0x14) = 0;
    *(__int64 *)(p + 0x18) = 0;
    *(void **)(p + 0x20) = g_14180aec8;
    *(int *)(p + 0x2c) = 0;
    *(__int64 *)(p + 0x30) = 0;
    memset(p + 0x10, 0, 4);
}
