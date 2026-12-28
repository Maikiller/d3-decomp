void sub_140545190(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140545330(void *s, unsigned int f)
{
    sub_140545190(s);
    if (f & 1) sub_140175470(s, 0xb00);
    return s;
}
