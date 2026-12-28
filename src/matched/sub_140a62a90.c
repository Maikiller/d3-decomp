void sub_140a61ef0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140a62a90(void *s, unsigned int f)
{
    sub_140a61ef0(s);
    if (f & 1) sub_140175470(s, 0x490);
    return s;
}
