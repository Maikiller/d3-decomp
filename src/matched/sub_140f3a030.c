void sub_140f39fb0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140f3a030(void *s, unsigned int f)
{
    sub_140f39fb0(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
