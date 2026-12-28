extern void sub_140788460(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14078aa60(void *p, unsigned int flags)
{
    sub_140788460(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
