extern void sub_140ba5700(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140ba5970(void *p, unsigned int flags)
{
    sub_140ba5700(p);
    if (flags & 1)
        sub_140175470(p, 0x5b8);
    return p;
}
