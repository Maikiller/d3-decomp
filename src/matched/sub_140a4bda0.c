extern void sub_140a4bd60(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140a4bda0(void *p, unsigned int flags)
{
    sub_140a4bd60(p);
    if (flags & 1)
        sub_140175470(p, 0x68);
    return p;
}
