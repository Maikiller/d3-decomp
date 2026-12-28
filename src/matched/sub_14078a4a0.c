extern void sub_140787f00(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14078a4a0(void *p, unsigned int flags)
{
    sub_140787f00(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
