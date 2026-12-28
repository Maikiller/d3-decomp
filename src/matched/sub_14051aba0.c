extern void sub_14051ab80(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14051aba0(void *self, unsigned int flags)
{
    sub_14051ab80(self);
    if (flags & 1)
        sub_140175470(self, 0xa88);
    return self;
}
