extern void sub_14055f9e0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14055fd80(void *p, unsigned int flags)
{
    sub_14055f9e0(p);
    if (flags & 1)
        sub_140175470(p, 0x188);
    return p;
}
