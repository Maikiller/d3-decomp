extern void sub_140971ef0(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1409723a0(void *self, unsigned int flags)
{
    sub_140971ef0(self);
    if (flags & 1)
        sub_140175470(self, 0x58);
    return self;
}
