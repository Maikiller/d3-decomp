extern void sub_140511670(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1405116d0(void *self, unsigned int flags)
{
    sub_140511670(self);
    if (flags & 1)
        sub_140175470(self, 0xc88);
    return self;
}
