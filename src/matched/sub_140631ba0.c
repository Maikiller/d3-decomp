extern void sub_140631820(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140631ba0(void *p, unsigned int flags)
{
    sub_140631820(p);
    if (flags & 1)
        sub_140175470(p, 0x110);
    return p;
}
