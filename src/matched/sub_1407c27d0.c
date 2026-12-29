#include <string.h>
void sub_140721b00(void *);
extern __int64 g_14180aec8;
void sub_1407c27d0(char *p) {
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(__int64 *)(p + 0x18) = 0;
    *(__int64 *)(p + 0x20) = 0;
    *(__int64 *)(p + 0x28) = g_14180aec8;
    memset(p + 0x10, 0, 4);
}
