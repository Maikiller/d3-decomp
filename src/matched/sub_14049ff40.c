extern void sub_14049f980(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_14049ff40(void *p, unsigned int flags)
{
    sub_14049f980(p);
    if (flags & 1)
        sub_140175470(p, 0x430);
    return p;
}
