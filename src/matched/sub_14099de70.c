extern void sub_14099dc50(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14099de70(void *p, unsigned int flags)
{
    sub_14099dc50(p);
    if (flags & 1)
        sub_140175470(p, 0x50);
    return p;
}
