extern void sub_1409cc100(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1409cc6b0(void *p, unsigned int flags)
{
    sub_1409cc100(p);
    if (flags & 1)
        sub_140175470(p, 0x50);
    return p;
}
