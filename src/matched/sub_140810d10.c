extern void sub_14080ffc0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140810d10(void *p, unsigned int flags)
{
    sub_14080ffc0(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
