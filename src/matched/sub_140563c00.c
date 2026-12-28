void sub_140563bc0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140563c00(void *s, unsigned int f)
{
    sub_140563bc0(s);
    if (f & 1) sub_140175470(s, 0xe0);
    return s;
}
