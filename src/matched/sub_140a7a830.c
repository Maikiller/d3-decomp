extern void sub_140a7a7e0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140a7a830(void *p, unsigned int flags)
{
    sub_140a7a7e0(p);
    if (flags & 1)
        sub_140175470(p, 0x10);
    return p;
}
