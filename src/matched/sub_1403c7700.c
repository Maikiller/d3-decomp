extern void *sub_1403535f0(void *);
extern void sub_1403c7690(void *, void *);

void sub_1403c7700(void *self)
{
    void *p = sub_1403535f0(self);
    if (p)
        sub_1403c7690(self, p);
}
