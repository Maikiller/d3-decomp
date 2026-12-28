void sub_1407f8630(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1407f8cf0(void *s, unsigned int f)
{
    sub_1407f8630(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
