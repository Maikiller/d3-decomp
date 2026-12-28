void sub_1408d73d0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1408d7790(void *s, unsigned int f)
{
    sub_1408d73d0(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
