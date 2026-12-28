extern void sub_140533db0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140533e10(void *p, unsigned int flags)
{
    sub_140533db0(p);
    if (flags & 1)
        sub_140175470(p, 0x110);
    return p;
}
