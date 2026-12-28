void sub_140545ca0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140545ce0(void *s, unsigned int f)
{
    sub_140545ca0(s);
    if (f & 1) sub_140175470(s, 0x11d8);
    return s;
}
