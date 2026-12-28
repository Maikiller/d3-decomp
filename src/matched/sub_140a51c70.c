extern void sub_140a519b0(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_140a51c70(void *p, unsigned int flags)
{
    sub_140a519b0(p);
    if (flags & 1)
        sub_140175470(p, 0x60);
    return p;
}
