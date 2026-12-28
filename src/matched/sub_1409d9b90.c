#include <string.h>

extern "C" void sub_140721b00(void *);
extern "C" void *g_14180aec8;
extern "C" void sub_1409d9b90(char *self)
{
    sub_140721b00(self);
    *(int *)(self + 0x14) = 0;
    *(void **)(self + 0x18) = g_14180aec8;
    *(int *)(self + 0x50) = 0;
    memset(self + 0x10, 0, 4);
}
