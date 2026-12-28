extern void sub_14071ece0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14071ef20(void *p, unsigned int flags)
{
    sub_14071ece0(p);
    if (flags & 1)
        sub_140175470(p, 0xf8);
    return p;
}
