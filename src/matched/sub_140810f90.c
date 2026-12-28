extern void sub_140810240(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140810f90(void *p, unsigned int flags)
{
    sub_140810240(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
