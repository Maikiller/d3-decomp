extern void sub_1408435c0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140843a80(void *p, unsigned int flags)
{
    sub_1408435c0(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
