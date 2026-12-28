extern void sub_14060b580(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14060bf30(void *p, unsigned int flags)
{
    sub_14060b580(p);
    if (flags & 1)
        sub_140175470(p, 0xe08);
    return p;
}
