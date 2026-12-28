void sub_140eb54f0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140eb5500(void *s, unsigned int f)
{
    sub_140eb54f0(s);
    if (f & 1) sub_140175470(s, 0x10);
    return s;
}
