extern void sub_140a51a70(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140a51d30(void *p, unsigned int flags)
{
    sub_140a51a70(p);
    if (flags & 1)
        sub_140175470(p, 0x50);
    return p;
}
