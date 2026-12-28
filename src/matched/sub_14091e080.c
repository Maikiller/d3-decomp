extern void sub_14091e010(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14091e080(void *p, unsigned int flags)
{
    sub_14091e010(p);
    if (flags & 1)
        sub_140175470(p, 0x110);
    return p;
}
