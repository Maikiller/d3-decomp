extern void sub_1405127b0(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140512850(void *self, unsigned int flags)
{
    sub_1405127b0(self);
    if (flags & 1)
        sub_140175470(self, 0xaf0);
    return self;
}
