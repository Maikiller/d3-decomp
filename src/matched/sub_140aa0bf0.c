extern void sub_140aa0b70(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140aa0bf0(void *self, unsigned int flags)
{
    sub_140aa0b70(self);
    if (flags & 1)
        sub_140175470(self, 0x58);
    return self;
}
