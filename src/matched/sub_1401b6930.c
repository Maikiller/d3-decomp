#include <string.h>
#pragma intrinsic(strcmp)
typedef struct { char name[0x90]; } E;
typedef struct { char pad[0x1a4]; int n; char pad2[8]; E *arr; } S;
int sub_1401b6930(const S *s, const char *name)
{
    int i;
    for (i = 0; i < s->n; i++)
        if (!strcmp(s->arr[i].name, name))
            return i;
    return -1;
}
