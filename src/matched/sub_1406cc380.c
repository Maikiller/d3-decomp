extern void sub_1406cc2e0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1406cc380(void *p, unsigned int flags)
{
    sub_1406cc2e0(p);
    if (flags & 1)
        sub_140175470(p, 0x50);
    return p;
}
