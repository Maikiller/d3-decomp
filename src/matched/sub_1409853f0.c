extern void sub_140984e70(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1409853f0(void *p, unsigned int flags)
{
    sub_140984e70(p);
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
