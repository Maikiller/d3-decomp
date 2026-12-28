void sub_140b1fa00(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140b1fb80(void *s, unsigned int f)
{
    sub_140b1fa00(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
