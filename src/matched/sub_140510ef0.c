extern void sub_140510e40(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140510ef0(void *self, unsigned int flags)
{
    sub_140510e40(self);
    if (flags & 1)
        sub_140175470(self, 0xf70);
    return self;
}
