void sub_1405cfb30(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1405cfb80(void *s, unsigned int f)
{
    sub_1405cfb30(s);
    if (f & 1) sub_140175470(s, 0xc68);
    return s;
}
