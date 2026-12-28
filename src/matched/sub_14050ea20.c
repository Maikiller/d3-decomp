extern void sub_14050e970(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14050ea20(void *self, unsigned int flags)
{
    sub_14050e970(self);
    if (flags & 1)
        sub_140175470(self, 0x11c0);
    return self;
}
