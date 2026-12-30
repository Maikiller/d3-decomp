#include <string.h>
extern void sub_140d722e0(void *, void *);
void sub_140d70c60(char *p, void **arg)
{
    if (p && *(void **)(p + 0x20)) {
        sub_140d722e0(*(void **)(p + 0x30), *arg);
        memset(arg, 0, 8);
        return;
    }
    memset(arg, 0, 8);
}
