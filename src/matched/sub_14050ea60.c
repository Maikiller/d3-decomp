typedef unsigned char u8;
extern int sub_1401ec000(void *p);
extern void sub_1401eb670(void *p, u8 b, void *x);
extern void sub_1401f92d0(void *p, u8 b, void *x);
typedef struct O O;
typedef void (*FN)(O *, u8, void *);
struct O { FN *vt; char pad[0x10]; u8 flags; };

void sub_14050ea60(char *self, u8 b, void *x)
{
    if (!sub_1401ec000(self)) {
        O *c, *d;
        sub_1401eb670(self, b, x);
        c = *(O **)(self + 0x11b8);
        if (c && (c->flags & 4))
            c->vt[0x90 / 8](c, b, x);
        sub_1401f92d0(self, b, x);
        d = *(O **)(self + 0x11b0);
        if (d)
            d->vt[0x90 / 8](d, b, x);
    }
}
