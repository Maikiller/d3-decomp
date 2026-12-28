extern void sub_140971f80(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140972420(void *self, unsigned int flags)
{
    sub_140971f80(self);
    if (flags & 1)
        sub_140175470(self, 0x58);
    return self;
}
