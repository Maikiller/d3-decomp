extern void sub_140f18070(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140f18370(void *p, unsigned int flags)
{
    sub_140f18070(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
