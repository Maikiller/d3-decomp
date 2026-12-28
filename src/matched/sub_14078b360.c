extern void sub_140788cc0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14078b360(void *p, unsigned int flags)
{
    sub_140788cc0(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
