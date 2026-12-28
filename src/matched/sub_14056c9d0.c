extern void sub_14056b350(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14056c9d0(void *p, unsigned int flags)
{
    sub_14056b350(p);
    if (flags & 1)
        sub_140175470(p, 0xe28);
    return p;
}
