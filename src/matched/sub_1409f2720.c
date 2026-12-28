extern void sub_1409f25f0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1409f2720(void *p, unsigned int flags)
{
    sub_1409f25f0(p);
    if (flags & 1)
        sub_140175470(p, 0xf8);
    return p;
}
