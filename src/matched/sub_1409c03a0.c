void sub_1409c0150(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1409c03a0(void *s, unsigned int f)
{
    sub_1409c0150(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
