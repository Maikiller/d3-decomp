void sub_140540810(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140540860(void *s, unsigned int f)
{
    sub_140540810(s);
    if (f & 1) sub_140175470(s, 0xcc0);
    return s;
}
