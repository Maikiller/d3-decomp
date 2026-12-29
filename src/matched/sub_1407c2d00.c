#include <string.h>
void sub_140721b00(void *);
extern __int64 g_14180aec8;
void sub_1407c2d00(char *p) {
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(int *)(p + 0x20) = 0;
    *(__int64 *)(p + 0x18) = g_14180aec8;
    *(int *)(p + 0x24) = -1;
    memset(p + 0x10, 0, 4);
}
