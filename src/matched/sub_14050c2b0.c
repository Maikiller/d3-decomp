extern void sub_14050c230(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14050c2b0(void *self, unsigned int flags)
{
    sub_14050c230(self);
    if (flags & 1)
        sub_140175470(self, 0x1190);
    return self;
}
