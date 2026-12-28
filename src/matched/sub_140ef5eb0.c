void sub_140ef5c70(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140ef5eb0(void *s, unsigned int f)
{
    sub_140ef5c70(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
