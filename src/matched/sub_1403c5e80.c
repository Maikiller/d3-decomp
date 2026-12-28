extern void *sub_1403c5f80(void *);
extern void sub_1403c5e10(void *, void *);

void sub_1403c5e80(void *self)
{
    void *p = sub_1403c5f80(self);
    if (p)
        sub_1403c5e10(self, p);
}
