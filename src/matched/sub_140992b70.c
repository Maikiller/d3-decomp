extern void sub_140992670(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140992b70(void *p, unsigned int flags)
{
    sub_140992670(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
