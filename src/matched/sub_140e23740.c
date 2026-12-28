void sub_140e23720(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140e23740(void *s, unsigned int f)
{
    sub_140e23720(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
