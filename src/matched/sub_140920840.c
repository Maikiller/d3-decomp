extern void sub_1409207e0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140920840(void *p, unsigned int flags)
{
    sub_1409207e0(p);
    if (flags & 1)
        sub_140175470(p, 0x10);
    return p;
}
