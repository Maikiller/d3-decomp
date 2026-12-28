extern void sub_1406c8540(void *self);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1406c85b0(void *self, unsigned int flags)
{
    sub_1406c8540(self);
    if (flags & 1)
        sub_140175470(self, 0xa60);
    return self;
}
