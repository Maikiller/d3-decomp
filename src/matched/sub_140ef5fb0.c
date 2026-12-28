void sub_140ef5d70(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140ef5fb0(void *s, unsigned int f)
{
    sub_140ef5d70(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
