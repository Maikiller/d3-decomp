extern void sub_140516090(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140516110(void *self, unsigned int flags)
{
    sub_140516090(self);
    if (flags & 1)
        sub_140175470(self, 0xc78);
    return self;
}
