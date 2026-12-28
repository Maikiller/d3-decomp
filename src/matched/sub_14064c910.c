extern void sub_14064c720(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14064c910(void *p, unsigned int flags)
{
    sub_14064c720(p);
    if (flags & 1)
        sub_140175470(p, 0x1b0);
    return p;
}
