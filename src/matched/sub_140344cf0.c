extern void sub_140344c80(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140344cf0(void *p, unsigned int flags)
{
    sub_140344c80(p);
    if (flags & 1)
        sub_140175470(p, 0xa0);
    return p;
}
