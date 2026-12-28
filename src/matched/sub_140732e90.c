#include <string.h>
#pragma intrinsic(strcmp)
char *sub_14017dce0(void *);
int sub_140732e90(void *a, char *b, char *c)
{
    char *x = sub_14017dce0(b + 8);
    char *y = sub_14017dce0(c + 8);
    return strcmp(x, y) == 0;
}
