extern void sub_14088b230(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14088b6c0(void *p, unsigned int flags)
{
    sub_14088b230(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
