extern void sub_1406d01d0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1406d0290(void *p, unsigned int flags)
{
    sub_1406d01d0(p);
    if (flags & 1)
        sub_140175470(p, 0xf8);
    return p;
}
