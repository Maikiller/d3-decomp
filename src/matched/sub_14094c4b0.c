#include <string.h>
extern void sub_140721b00(char *);
extern char *g_14180aec8;
void sub_14094c4b0(char *p) {
    sub_140721b00(p);
    *(int *)(p + 0x14) = 0;
    *(char **)(p + 0x18) = g_14180aec8;
    *(int *)(p + 0x28) = 0;
    *(char **)(p + 0x20) = g_14180aec8;
    memset(p + 0x10, 0, 4);
}
