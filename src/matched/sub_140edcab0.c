extern void sub_140edc840(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140edcab0(void *p, unsigned int flags)
{
    sub_140edc840(p);
    if (flags & 1)
        sub_140175470(p, 0x68);
    return p;
}
