#include <string.h>
extern void sub_140721b00(char *);
extern char *g_14180aec8;
void sub_140807ab0(char *p) {
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(__int64 *)(p + 0x18) = 0;
    *(int *)(p + 0x28) = 0;
    *(char * *)(p + 0x20) = g_14180aec8;
    *(__int64 *)(p + 0x30) = 0;
    *(int *)(p + 0x2c) = 0;
    memset(p + 0x10, 0, 4);
}
