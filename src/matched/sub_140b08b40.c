extern void sub_140b08550(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140b08b40(void *p, unsigned int flags)
{
    sub_140b08550(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
