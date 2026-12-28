extern void sub_1405165e0(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140516600(void *self, unsigned int flags)
{
    sub_1405165e0(self);
    if (flags & 1)
        sub_140175470(self, 0xc98);
    return self;
}
