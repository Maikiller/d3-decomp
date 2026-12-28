extern void sub_140b7fd40(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140b7fdf0(void *p, unsigned int flags)
{
    sub_140b7fd40(p);
    if (flags & 1)
        sub_140175470(p, 0xe0);
    return p;
}
