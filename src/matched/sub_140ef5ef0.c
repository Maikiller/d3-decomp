void sub_140ef5cb0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140ef5ef0(void *s, unsigned int f)
{
    sub_140ef5cb0(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
