extern void sub_140bdbbe0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140bdbd50(void *p, unsigned int flags)
{
    sub_140bdbbe0(p);
    if (flags & 1)
        sub_140175470(p, 0x50);
    return p;
}
