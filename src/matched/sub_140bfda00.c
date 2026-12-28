extern void sub_140bfd940(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140bfda00(void *p, unsigned int flags)
{
    sub_140bfd940(p);
    if (flags & 1)
        sub_140175470(p, 0x80);
    return p;
}
