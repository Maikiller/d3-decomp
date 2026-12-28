extern void sub_140ef5cf0(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140ef5f30(void *self, unsigned int flags)
{
    sub_140ef5cf0(self);
    if (flags & 1)
        sub_140175470(self, 0x58);
    return self;
}
