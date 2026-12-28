extern void sub_140b19380(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140b19420(void *p, unsigned int flags)
{
    sub_140b19380(p);
    if (flags & 1)
        sub_140175470(p, 0x10);
    return p;
}
