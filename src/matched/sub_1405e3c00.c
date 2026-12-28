extern void sub_1405e2990(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1405e3c00(void *p, unsigned int flags)
{
    sub_1405e2990(p);
    if (flags & 1)
        sub_140175470(p, 0x5b8);
    return p;
}
