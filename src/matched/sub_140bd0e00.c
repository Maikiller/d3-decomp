extern void sub_140bd0d70(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140bd0e00(void *p, unsigned int flags)
{
    sub_140bd0d70(p);
    if (flags & 1)
        sub_140175470(p, 0x60);
    return p;
}
