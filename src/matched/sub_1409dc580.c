extern void sub_1409dc400(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1409dc580(void *p, unsigned int flags)
{
    sub_1409dc400(p);
    if (flags & 1)
        sub_140175470(p, 0x60);
    return p;
}
