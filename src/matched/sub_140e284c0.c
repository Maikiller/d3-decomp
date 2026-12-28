extern void sub_140e28260(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140e284c0(void *p, unsigned int flags)
{
    sub_140e28260(p);
    if (flags & 1)
        sub_140175470(p, 0x68);
    return p;
}
