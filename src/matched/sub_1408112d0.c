void sub_140810560(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1408112d0(void *s, unsigned int f)
{
    sub_140810560(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
