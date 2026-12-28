extern void sub_140ab8970(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140ab8ca0(void *p, unsigned int flags)
{
    sub_140ab8970(p);
    if (flags & 1)
        sub_140175470(p, 0xa0);
    return p;
}
