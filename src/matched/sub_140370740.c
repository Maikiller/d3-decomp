void sub_1403704d0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140370740(void *s, unsigned int f)
{
    sub_1403704d0(s);
    if (f & 1) sub_140175470(s, 0x2a8);
    return s;
}
