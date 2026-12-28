extern void sub_14088b150(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14088b5c0(void *self, unsigned int flags)
{
    sub_14088b150(self);
    if (flags & 1)
        sub_140175470(self, 0x58);
    return self;
}
