extern void sub_1406c8cd0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1406c8f40(void *p, unsigned int flags)
{
    sub_1406c8cd0(p);
    if (flags & 1)
        sub_140175470(p, 0x2f0);
    return p;
}
