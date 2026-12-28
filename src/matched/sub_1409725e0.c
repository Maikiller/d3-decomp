void sub_140972130(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1409725e0(void *s, unsigned int f)
{
    sub_140972130(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
