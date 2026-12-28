extern void sub_1405198f0(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1405199a0(void *self, unsigned int flags)
{
    sub_1405198f0(self);
    if (flags & 1)
        sub_140175470(self, 0x17a0);
    return self;
}
