struct L { struct L *next; struct L **pprev; };
struct L2 { struct L2 *next; struct L2 **pprev; };
extern void *vt_1798d0[];
extern void sub_14017b760(void *, void *);
typedef void (*F)(void *, void *, int);
struct C { void **vt; char pad[0x48]; struct L2 a; char p1[0x10]; struct L2 b; char p2[8]; F *f; char store[0x10]; void *p; };
void sub_1401798d0(struct C *c)
{
    c->vt = vt_1798d0;
    if (c->p) sub_14017b760(c->p, c);
    (*c->f)(c->store, 0, 0);
    if (c->b.next) {
        *c->b.pprev = c->b.next;
        c->b.next->pprev = c->b.pprev;
    }
    c->b.pprev = 0; c->b.next = 0;
    if (c->a.next) {
        *c->a.pprev = c->a.next;
        c->a.next->pprev = c->a.pprev;
    }
    c->a.next = 0; c->a.pprev = 0;
}
