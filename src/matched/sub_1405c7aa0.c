void sub_1405c7180(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1405c7aa0(void *s, unsigned int f)
{
    sub_1405c7180(s);
    if (f & 1) sub_140175470(s, 0x2a0);
    return s;
}
