extern void sub_1408e9080(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1408e9240(void *p, unsigned int flags)
{
    sub_1408e9080(p);
    if (flags & 1)
        sub_140175470(p, 0x60);
    return p;
}
