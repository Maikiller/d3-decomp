void sub_140810280(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140810fd0(void *s, unsigned int f)
{
    sub_140810280(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
