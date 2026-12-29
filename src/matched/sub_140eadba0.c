#include <string.h>
typedef struct V { unsigned short type; long long val; } V;
void sub_140eadd60(V *, long long);
V *sub_140eadba0(V *p) {
    p->type = 2;
    memset(&p->val, 0, sizeof(p->val));
    sub_140eadd60(p, 0);
    return p;
}
