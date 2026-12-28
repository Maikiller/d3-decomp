void sub_140789230(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14078b920(void *s, unsigned int f)
{
    sub_140789230(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
