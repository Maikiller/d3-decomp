extern void *sub_1403cdcb0(void *);
extern void sub_1403cd800(void *, void *);

void sub_1403cd880(void *self)
{
    void *p = sub_1403cdcb0(self);
    if (p)
        sub_1403cd800(self, p);
}
