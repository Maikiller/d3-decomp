extern void *sub_1404abe10(void *);
extern void sub_1404abca0(void *, void *);

void sub_1404abd00(void *self)
{
    void *p = sub_1404abe10(self);
    if (p)
        sub_1404abca0(self, p);
}
