extern void sub_14086c1a0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14086c610(void *p, unsigned int flags)
{
    sub_14086c1a0(p);
    if (flags & 1)
        sub_140175470(p, 0x80);
    return p;
}
