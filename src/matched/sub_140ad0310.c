extern void sub_140ad02d0(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140ad0310(void *self, unsigned int flags)
{
    sub_140ad02d0(self);
    if (flags & 1)
        sub_140175470(self, 0x58);
    return self;
}
