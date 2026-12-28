void sub_14080fd90(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140810a50(void *s, unsigned int f)
{
    sub_14080fd90(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
