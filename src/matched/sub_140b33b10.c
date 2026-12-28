extern void sub_140b33170(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140b33b10(void *self, unsigned int flags)
{
    sub_140b33170(self);
    if (flags & 1)
        sub_140175470(self, 0xc98);
    return self;
}
