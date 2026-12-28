extern void sub_140514ec0(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140514f60(void *self, unsigned int flags)
{
    sub_140514ec0(self);
    if (flags & 1)
        sub_140175470(self, 0xe70);
    return self;
}
