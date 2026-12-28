extern void sub_14091f3a0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14091f400(void *p, unsigned int flags)
{
    sub_14091f3a0(p);
    if (flags & 1)
        sub_140175470(p, 0x110);
    return p;
}
