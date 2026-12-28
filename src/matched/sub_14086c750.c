extern void sub_14086c2e0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14086c750(void *p, unsigned int flags)
{
    sub_14086c2e0(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
