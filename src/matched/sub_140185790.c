#include <string.h>
#pragma intrinsic(strcmp)
extern "C" char *sub_14017dce0(void *);
extern "C" int sub_140185790(void *a, char *o, char *c)
{
    char *x = sub_14017dce0(c + 8);
    char *y = sub_14017dce0(o + 8);
    return strcmp(y, x) == 0;
}
