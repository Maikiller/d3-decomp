#include <string.h>
typedef struct { __int64 p; int a, b; } R;
typedef struct { char pad[0x14]; int a; int b; char pad2[0x21c]; R *arr; } S;
void sub_1401b3fb0(R *ret, S *s, int i)
{
    if (i == -1) {
        i = s->b;
        { int a = s->a; memset(&ret->p, 0, 8); ret->a = a; }
        ret->b = i;
        return;
    }
    *ret = s->arr[(unsigned)i];
}
