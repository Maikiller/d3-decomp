extern void sub_1408aadc0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1408ab140(void *p, unsigned int flags)
{
    sub_1408aadc0(p);
    if (flags & 1)
        sub_140175470(p, 0x50);
    return p;
}
