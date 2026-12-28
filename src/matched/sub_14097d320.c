void sub_14097d070(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14097d320(void *s, unsigned int f)
{
    sub_14097d070(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
