extern void sub_14050d540(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14050d590(void *self, unsigned int flags)
{
    sub_14050d540(self);
    if (flags & 1)
        sub_140175470(self, 0x14b0);
    return self;
}
