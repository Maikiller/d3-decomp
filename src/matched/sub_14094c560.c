#include <string.h>
extern "C" void sub_140721b00(void *);
extern "C" __int64 g_14180aec8;
extern "C" void sub_14094c560(char *p) {
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(__int64 *)(p + 0x28) = g_14180aec8;
    memset(p + 0x10, 0, 4);
}
