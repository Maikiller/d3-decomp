extern void sub_140af5f90(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140af6020(void *p, unsigned int flags)
{
    sub_140af5f90(p);
    if (flags & 1)
        sub_140175470(p, 0x50);
    return p;
}
