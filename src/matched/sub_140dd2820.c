void sub_140175be0(void *);
#include <string.h>
void sub_140dd2820(char *p) {
    if (!p) return;
    if (*(void **)(p + 0x8)) sub_140175be0(*(void **)(p + 0x8));
    if (*(void **)(p + 0x10)) sub_140175be0(*(void **)(p + 0x10));
    memset(p, 0, 0x18);
}
