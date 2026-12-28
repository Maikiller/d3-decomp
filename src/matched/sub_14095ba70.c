extern void sub_14095b820(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14095ba70(void *p, unsigned int flags)
{
    sub_14095b820(p);
    if (flags & 1)
        sub_140175470(p, 0x50);
    return p;
}
