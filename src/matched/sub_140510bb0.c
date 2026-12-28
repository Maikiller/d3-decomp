extern void sub_140510b80(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140510bb0(void *self, unsigned int flags)
{
    sub_140510b80(self);
    if (flags & 1)
        sub_140175470(self, 0xf58);
    return self;
}
