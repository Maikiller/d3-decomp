extern void sub_140ba9a60(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140ba9ac0(void *p, unsigned int flags)
{
    sub_140ba9a60(p);
    if (flags & 1)
        sub_140175470(p, 0x2f0);
    return p;
}
