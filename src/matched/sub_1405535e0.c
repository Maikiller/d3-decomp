void sub_140552f90(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1405535e0(void *s, unsigned int f)
{
    sub_140552f90(s);
    if (f & 1) sub_140175470(s, 0x588);
    return s;
}
