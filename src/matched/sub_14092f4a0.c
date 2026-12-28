void sub_14092f430(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14092f4a0(void *s, unsigned int f)
{
    sub_14092f430(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
