extern void sub_140ee4dd0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140ee50e0(void *p, unsigned int flags)
{
    sub_140ee4dd0(p);
    if (flags & 1)
        sub_140175470(p, 0x50);
    return p;
}
