void sub_140df9330(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140df9350(void *s, unsigned int f)
{
    sub_140df9330(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
