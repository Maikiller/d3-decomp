extern void sub_1407f86b0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1407f8d70(void *p, unsigned int flags)
{
    sub_1407f86b0(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
