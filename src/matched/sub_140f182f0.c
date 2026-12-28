void sub_140f17ff0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140f182f0(void *s, unsigned int f)
{
    sub_140f17ff0(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
