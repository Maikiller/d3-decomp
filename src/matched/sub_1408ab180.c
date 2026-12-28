void sub_1408aadf0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1408ab180(void *s, unsigned int f)
{
    sub_1408aadf0(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
