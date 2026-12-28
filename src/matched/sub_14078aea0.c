void sub_140788830(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14078aea0(void *s, unsigned int f)
{
    sub_140788830(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
