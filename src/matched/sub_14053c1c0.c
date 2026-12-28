void sub_14053c0a0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14053c1c0(void *s, unsigned int f)
{
    sub_14053c0a0(s);
    if (f & 1) sub_140175470(s, 0x320);
    return s;
}
