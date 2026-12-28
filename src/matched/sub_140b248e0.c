void sub_140b239e0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140b248e0(void *s, unsigned int f)
{
    sub_140b239e0(s);
    if (f & 1) sub_140175470(s, 0x548);
    return s;
}
