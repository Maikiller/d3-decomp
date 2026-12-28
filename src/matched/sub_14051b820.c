extern void sub_14051b7e0(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14051b820(void *self, unsigned int flags)
{
    sub_14051b7e0(self);
    if (flags & 1)
        sub_140175470(self, 0xc78);
    return self;
}
