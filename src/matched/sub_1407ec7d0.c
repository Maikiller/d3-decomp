extern void sub_1407ec3c0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1407ec7d0(void *p, unsigned int flags)
{
    sub_1407ec3c0(p);
    if (flags & 1)
        sub_140175470(p, 0xf0);
    return p;
}
