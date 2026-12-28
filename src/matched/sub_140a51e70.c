extern void sub_140a51bb0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140a51e70(void *p, unsigned int flags)
{
    sub_140a51bb0(p);
    if (flags & 1)
        sub_140175470(p, 0x68);
    return p;
}
