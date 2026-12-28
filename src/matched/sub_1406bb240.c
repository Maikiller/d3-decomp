extern void sub_1406ba3b0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1406bb240(void *p, unsigned int flags)
{
    sub_1406ba3b0(p);
    if (flags & 1)
        sub_140175470(p, 0x68);
    return p;
}
