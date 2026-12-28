extern void sub_140788d00(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14078b3a0(void *p, unsigned int flags)
{
    sub_140788d00(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
