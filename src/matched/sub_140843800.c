extern void sub_140843370(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140843800(void *p, unsigned int flags)
{
    sub_140843370(p);
    if (flags & 1)
        sub_140175470(p, 0x80);
    return p;
}
