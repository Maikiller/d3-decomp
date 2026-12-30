#include <string.h>
extern char *sub_1401983c0(char *);
extern void sub_1401eb9b0(char *, __int64 *);
void sub_1405d8960(char *p, __int64 *out) {
    char *v = sub_1401983c0(p + 0xa60);
    if (*(int *)(v + 0x4c4) != -1)
        sub_1401eb9b0(v, out);
    else
        memset(out, 0, 8);
}
