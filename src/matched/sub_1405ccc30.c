extern void sub_1405cbc70(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1405ccc30(void *self, unsigned int flags)
{
    sub_1405cbc70(self);
    if (flags & 1)
        sub_140175470(self, 0x21b8);
    return self;
}
