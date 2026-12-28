extern void sub_140662170(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1406621f0(void *p, unsigned int flags)
{
    sub_140662170(p);
    if (flags & 1)
        sub_140175470(p, 0x90);
    return p;
}
