extern void sub_1405d9420(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1405d9440(void *self, unsigned int flags)
{
    sub_1405d9420(self);
    if (flags & 1)
        sub_140175470(self, 0xc78);
    return self;
}
