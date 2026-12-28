void sub_1405302c0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140530330(void *s, unsigned int f)
{
    sub_1405302c0(s);
    if (f & 1) sub_140175470(s, 0x650);
    return s;
}
