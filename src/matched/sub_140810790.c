void sub_14080faf0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140810790(void *s, unsigned int f)
{
    sub_14080faf0(s);
    if (f & 1) sub_140175470(s, 0x98);
    return s;
}
