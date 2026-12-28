extern void sub_140851c90(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1408520a0(void *p, unsigned int flags)
{
    sub_140851c90(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
