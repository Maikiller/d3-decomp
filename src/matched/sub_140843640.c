void sub_1408431b0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140843640(void *s, unsigned int f)
{
    sub_1408431b0(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
