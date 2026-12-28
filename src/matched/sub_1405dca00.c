extern void sub_1405dc8f0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1405dca00(void *p, unsigned int flags)
{
    sub_1405dc8f0(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
