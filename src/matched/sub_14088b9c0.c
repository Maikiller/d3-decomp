extern void sub_14088b540(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14088b9c0(void *p, unsigned int flags)
{
    sub_14088b540(p);
    if (flags & 1)
        sub_140175470(p, 0xf8);
    return p;
}
