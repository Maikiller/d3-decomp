extern void sub_1406375d0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140637f80(void *p, unsigned int flags)
{
    sub_1406375d0(p);
    if (flags & 1)
        sub_140175470(p, 0x8b8);
    return p;
}
