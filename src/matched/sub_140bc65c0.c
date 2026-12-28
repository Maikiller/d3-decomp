extern void sub_140bc6500(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140bc65c0(void *p, unsigned int flags)
{
    sub_140bc6500(p);
    if (flags & 1)
        sub_140175470(p, 0x68);
    return p;
}
