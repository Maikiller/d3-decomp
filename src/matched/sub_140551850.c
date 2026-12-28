void sub_140551800(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140551850(void *s, unsigned int f)
{
    sub_140551800(s);
    if (f & 1) sub_140175470(s, 0x898);
    return s;
}
