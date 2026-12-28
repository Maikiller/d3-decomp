extern void *sub_1406fd100(void *);
extern void sub_1406fce30(void *, void *);

void sub_1406fcf10(void *self)
{
    void *p = sub_1406fd100(self);
    if (p)
        sub_1406fce30(self, p);
}
