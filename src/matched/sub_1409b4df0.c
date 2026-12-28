extern void sub_1409b4b10(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1409b4df0(void *p, unsigned int flags)
{
    sub_1409b4b10(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
