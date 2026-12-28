extern void sub_140651030(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140651620(void *p, unsigned int flags)
{
    sub_140651030(p);
    if (flags & 1)
        sub_140175470(p, 0x818);
    return p;
}
