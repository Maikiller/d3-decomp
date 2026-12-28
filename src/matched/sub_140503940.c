extern void sub_140502a10(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140503940(void *self, unsigned int flags)
{
    sub_140502a10(self);
    if (flags & 1)
        sub_140175470(self, 0x2150);
    return self;
}
