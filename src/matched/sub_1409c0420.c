void sub_1409c01c0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1409c0420(void *s, unsigned int f)
{
    sub_1409c01c0(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
