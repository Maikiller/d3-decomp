#include <string.h>
extern void sub_140721b00(void *);
extern void *volatile g_14180aec8;
void sub_1409b23e0(char *m) {
    sub_140721b00(m);
    *(int *)(m + 0x14) = 0;
    *(void **)(m + 0x18) = g_14180aec8;
    *(void **)(m + 0x20) = g_14180aec8;
    *(__int64 *)(m + 0x28) = 0;
    memset(m + 0x10, 0, 4);
}
