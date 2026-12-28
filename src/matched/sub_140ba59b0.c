void sub_140bcf1e0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140ba59b0(void *s, unsigned int f)
{
    sub_140bcf1e0(s);
    if (f & 1) sub_140175470(s, 0x98);
    return s;
}
