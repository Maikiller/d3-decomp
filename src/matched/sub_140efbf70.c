void sub_140efbef0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140efbf70(void *s, unsigned int f)
{
    sub_140efbef0(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
