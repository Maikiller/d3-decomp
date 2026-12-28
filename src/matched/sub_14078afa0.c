extern void sub_140788920(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14078afa0(void *p, unsigned int flags)
{
    sub_140788920(p);
    if (flags & 1)
        sub_140175470(p, 0x80);
    return p;
}
