extern void sub_14089c190(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14089c250(void *p, unsigned int flags)
{
    sub_14089c190(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
