extern void sub_140810030(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140810d90(void *p, unsigned int flags)
{
    sub_140810030(p);
    if (flags & 1)
        sub_140175470(p, 0x50);
    return p;
}
