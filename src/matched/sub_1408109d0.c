void sub_14080fd10(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1408109d0(void *s, unsigned int f)
{
    sub_14080fd10(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
