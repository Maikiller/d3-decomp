extern void sub_140953f50(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1409541c0(void *p, unsigned int flags)
{
    sub_140953f50(p);
    if (flags & 1)
        sub_140175470(p, 0x80);
    return p;
}
