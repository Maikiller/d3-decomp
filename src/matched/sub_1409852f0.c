void sub_140984d70(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1409852f0(void *s, unsigned int f)
{
    sub_140984d70(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
