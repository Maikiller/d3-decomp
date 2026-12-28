extern void sub_1408d7520(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1408d7910(void *p, unsigned int flags)
{
    sub_1408d7520(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
