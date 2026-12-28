extern void sub_140523760(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140523960(void *p, unsigned int flags)
{
    sub_140523760(p);
    if (flags & 1)
        sub_140175470(p, 0x188);
    return p;
}
