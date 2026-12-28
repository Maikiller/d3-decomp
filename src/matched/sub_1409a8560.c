void sub_1409a84b0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1409a8560(void *s, unsigned int f)
{
    sub_1409a84b0(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
