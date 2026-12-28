void sub_1405c4110(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1405c41e0(void *s, unsigned int f)
{
    sub_1405c4110(s);
    if (f & 1) sub_140175470(s, 0xc70);
    return s;
}
