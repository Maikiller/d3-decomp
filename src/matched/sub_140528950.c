extern void sub_1405285f0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140528950(void *p, unsigned int flags)
{
    sub_1405285f0(p);
    if (flags & 1)
        sub_140175470(p, 0x610);
    return p;
}
