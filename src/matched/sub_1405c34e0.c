extern void sub_1405c34b0(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1405c34e0(void *self, unsigned int flags)
{
    sub_1405c34b0(self);
    if (flags & 1)
        sub_140175470(self, 0x910);
    return self;
}
