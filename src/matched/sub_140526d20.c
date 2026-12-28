extern void sub_140526570(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140526d20(void *p, unsigned int flags)
{
    sub_140526570(p);
    if (flags & 1)
        sub_140175470(p, 0x2f0);
    return p;
}
