extern void sub_14088b3d0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14088b840(void *p, unsigned int flags)
{
    sub_14088b3d0(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
