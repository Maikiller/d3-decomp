extern void sub_140bd7ac0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140bd7b30(void *p, unsigned int flags)
{
    sub_140bd7ac0(p);
    if (flags & 1)
        sub_140175470(p, 0x188);
    return p;
}
