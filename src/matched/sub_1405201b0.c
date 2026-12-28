extern void sub_14051f680(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1405201b0(void *p, unsigned int flags)
{
    sub_14051f680(p);
    if (flags & 1)
        sub_140175470(p, 0xe0);
    return p;
}
