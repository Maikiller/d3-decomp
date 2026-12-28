extern void sub_14068a700(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14068b2a0(void *p, unsigned int flags)
{
    sub_14068a700(p);
    if (flags & 1)
        sub_140175470(p, 0x8b8);
    return p;
}
