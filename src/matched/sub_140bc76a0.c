extern void sub_140bc7690(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140bc76a0(void *p, unsigned int flags)
{
    sub_140bc7690(p);
    if (flags & 1)
        sub_140175470(p, 0x60);
    return p;
}
