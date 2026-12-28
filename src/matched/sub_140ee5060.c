void sub_140ee4d50(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140ee5060(void *s, unsigned int f)
{
    sub_140ee4d50(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
