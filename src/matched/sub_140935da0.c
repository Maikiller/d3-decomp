void sub_140935490(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140935da0(void *s, unsigned int f)
{
    sub_140935490(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
