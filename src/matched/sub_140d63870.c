#include <string.h>
void sub_140cfb270(void *, void *);

int sub_140d63870(void *ctx, void **p)
{
    if (p) {
        if (*p)
            sub_140cfb270(ctx, *p);
        memset(p, 0, 0x20);
    }
    return 0;
}
