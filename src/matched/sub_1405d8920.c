extern void sub_1405d8900(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1405d8920(void *self, unsigned int flags)
{
    sub_1405d8900(self);
    if (flags & 1)
        sub_140175470(self, 0xc78);
    return self;
}
