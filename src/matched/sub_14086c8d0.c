extern void sub_14086c430(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14086c8d0(void *p, unsigned int flags)
{
    sub_14086c430(p);
    if (flags & 1)
        sub_140175470(p, 0x50);
    return p;
}
