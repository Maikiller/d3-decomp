extern void sub_1404f12b0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1404f1380(void *p, unsigned int flags)
{
    sub_1404f12b0(p);
    if (flags & 1)
        sub_140175470(p, 0x158);
    return p;
}
