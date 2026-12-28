extern void sub_1409f2630(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1409f2760(void *p, unsigned int flags)
{
    sub_1409f2630(p);
    if (flags & 1)
        sub_140175470(p, 0xa0);
    return p;
}
