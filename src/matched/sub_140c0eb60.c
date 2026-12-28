extern void sub_140c0ea60(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140c0eb60(void *p, unsigned int flags)
{
    sub_140c0ea60(p);
    if (flags & 1)
        sub_140175470(p, 0x50);
    return p;
}
