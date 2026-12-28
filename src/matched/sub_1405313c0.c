extern void sub_140530e50(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1405313c0(void *p, unsigned int flags)
{
    sub_140530e50(p);
    if (flags & 1)
        sub_140175470(p, 0x408);
    return p;
}
