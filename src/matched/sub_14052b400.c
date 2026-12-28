extern void sub_14052b340(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14052b400(void *p, unsigned int flags)
{
    sub_14052b340(p);
    if (flags & 1)
        sub_140175470(p, 0x100);
    return p;
}
