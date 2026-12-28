extern void sub_140950230(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140950390(void *p, unsigned int flags)
{
    sub_140950230(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
