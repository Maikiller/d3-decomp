extern void sub_140b08970(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140b08ec0(void *self, unsigned int flags)
{
    sub_140b08970(self);
    if (flags & 1)
        sub_140175470(self, 0x58);
    return self;
}
