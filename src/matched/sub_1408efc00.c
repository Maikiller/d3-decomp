extern void sub_1408efa80(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1408efc00(void *p, unsigned int flags)
{
    sub_1408efa80(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
