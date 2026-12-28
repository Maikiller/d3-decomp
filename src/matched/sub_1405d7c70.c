extern void sub_1405d7c50(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1405d7c70(void *self, unsigned int flags)
{
    sub_1405d7c50(self);
    if (flags & 1)
        sub_140175470(self, 0x58);
    return self;
}
