typedef int (*VF)(void *);
struct X { char d[0x488]; int state; };
struct Slot { char a[0x2e0]; struct X x; char b[0x30a0 - 0x2e0 - 0x48c]; };
extern void G(struct X *);
void sub_140392600(char *self, int t)
{
    int i = (*(VF **)self)[102](self);
    struct X *x = &((struct Slot *)self)[i].x;
    int s;
    switch (t) { case 1: s = 2; break; default: s = 3; }
    G(x);
    x->state = s;
}
