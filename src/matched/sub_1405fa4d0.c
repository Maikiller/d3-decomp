extern void sub_1405f9f90(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1405fa4d0(void *p, unsigned int flags)
{
    sub_1405f9f90(p);
    if (flags & 1)
        sub_140175470(p, 0x338);
    return p;
}
