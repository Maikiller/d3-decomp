#include <string.h>
typedef struct { void *a; char b[1]; } Src;
extern int sub_1401ec070(void *self, void *p);
extern Src *sub_1401ba3b0(void);
extern void sub_1401ba4e0(void *ret, void *a, void *b);
typedef struct { char pad[0x20]; void *p; } Sub;

void *sub_14050d7e0(char *self, void *ret, void *arg)
{
    if ((self[0x18] & 4) && sub_1401ec070(self, arg)) {
        Sub *s = *(Sub **)(self + 0x538);
        const char *str;
        if (s && s->p) {
            sub_1401ba4e0(ret, *(void **)(self + 0x30), self + 0x38);
            return ret;
        }
        str = ((const char *(*)(void *))(*(void ***)self)[0x100 / 8])(self);
        if (str && (int)strlen(str) != 0) {
            sub_1401ba4e0(ret, *(void **)(self + 0x30), self + 0x38);
            return ret;
        }
    }
    {
        Src *q = sub_1401ba3b0();
        sub_1401ba4e0(ret, q->a, q->b);
    }
    return ret;
}
