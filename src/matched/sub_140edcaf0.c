extern void sub_140edc8a0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140edcaf0(void *p, unsigned int flags)
{
    sub_140edc8a0(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
