extern void sub_140511a30(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140511a50(void *self, unsigned int flags)
{
    sub_140511a30(self);
    if (flags & 1)
        sub_140175470(self, 0xa90);
    return self;
}
