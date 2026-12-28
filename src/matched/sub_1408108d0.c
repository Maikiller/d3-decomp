extern void sub_14080fc10(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1408108d0(void *p, unsigned int flags)
{
    sub_14080fc10(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
