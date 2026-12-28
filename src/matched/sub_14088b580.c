extern void sub_14088b110(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14088b580(void *p, unsigned int flags)
{
    sub_14088b110(p);
    if (flags & 1)
        sub_140175470(p, 0x68);
    return p;
}
