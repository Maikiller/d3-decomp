#include <string.h>
extern void sub_140721b00(char *);
extern char *g_14180aec8;
void sub_1408743c0(char *p) {
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(char * *)(p + 0x18) = g_14180aec8;
    *(char * *)(p + 0x30) = g_14180aec8;
    *(int *)(p + 0x38) = 0;
    memset(p + 0x10, 0, 4);
}
