extern void sub_14050f030(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14050f0e0(void *self, unsigned int flags)
{
    sub_14050f030(self);
    if (flags & 1)
        sub_140175470(self, 0xf90);
    return self;
}
