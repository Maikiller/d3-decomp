#include <string.h>
extern void sub_140721b00(void *);
extern void *volatile g_14180aec8;
void sub_140a58b40(char *m) {
    sub_140721b00(m);
    *(int *)(m + 0x34) = 0;
    *(void **)(m + 0x38) = g_14180aec8;
    *(void **)(m + 0x40) = g_14180aec8;
    *(__int64 *)(m + 0x48) = 0;
    memset(m + 0x30, 0, 4);
}
