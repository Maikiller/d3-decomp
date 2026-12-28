void sub_14055c910(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14055c970(void *s, unsigned int f)
{
    sub_14055c910(s);
    if (f & 1) sub_140175470(s, 0xca8);
    return s;
}
