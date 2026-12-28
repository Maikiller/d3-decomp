extern void sub_1406acd20(void *p);
extern void sub_140175470(void *p, unsigned __int64 size);

void *sub_1406adb70(void *p, unsigned int flags)
{
    sub_1406acd20(p);
    if (flags & 1)
        sub_140175470(p, 0x350);
    return p;
}
