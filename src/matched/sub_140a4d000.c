extern void sub_140a4cfc0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140a4d000(void *p, unsigned int flags)
{
    sub_140a4cfc0(p);
    if (flags & 1)
        sub_140175470(p, 0x80);
    return p;
}
