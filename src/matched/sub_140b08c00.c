extern void sub_140b08620(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140b08c00(void *p, unsigned int flags)
{
    sub_140b08620(p);
    if (flags & 1)
        sub_140175470(p, 0x60);
    return p;
}
