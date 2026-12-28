extern int sub_1401ebca0(void *self, int *ev, int *a);
extern void sub_14050e040(void *self);
typedef struct { void (*fn)(void *); } Cb;

int sub_14050d6f0(char *self, int *ev, int *a)
{
    switch (*ev) {
    case 1:
        if (*a == 7) {
            Cb *c;
            if (!*(int *)(self + 0xa44))
                return 0;
            c = *(Cb **)(self + 0x538);
            if (c && c->fn)
                c->fn(self + 0x30);
        }
        break;
    case 6:
        sub_1401ebca0(self, ev, a);
        sub_14050e040(self);
        return 0;
    }
    return sub_1401ebca0(self, ev, a);
}
