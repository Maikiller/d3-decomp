extern void sub_14051dd30(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14051e0e0(void *p, unsigned int flags)
{
    sub_14051dd30(p);
    if (flags & 1)
        sub_140175470(p, 0x558);
    return p;
}
