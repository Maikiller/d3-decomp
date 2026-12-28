void sub_1407879b0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140789e60(void *s, unsigned int f)
{
    sub_1407879b0(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
