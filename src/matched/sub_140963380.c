void sub_140963110(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140963380(void *s, unsigned int f)
{
    sub_140963110(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
