void sub_1409926f0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140992bf0(void *s, unsigned int f)
{
    sub_1409926f0(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
