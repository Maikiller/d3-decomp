#include <string.h>
typedef struct F { char pad[0x2a0]; void *x; } F;
void sub_140d87990(void *);
int sub_140d85ed0(F *p, int b, int c, void **out)
{
    memset(out, 0, sizeof(*out));
    if (p->x)
        sub_140d87990(p->x);
    return 0;
}
