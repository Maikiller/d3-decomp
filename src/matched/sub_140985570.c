extern void sub_140984ff0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140985570(void *p, unsigned int flags)
{
    sub_140984ff0(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
