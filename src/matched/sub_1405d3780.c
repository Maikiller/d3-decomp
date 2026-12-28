void sub_1405d3700(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1405d3780(void *s, unsigned int f)
{
    sub_1405d3700(s);
    if (f & 1) sub_140175470(s, 0x2f0);
    return s;
}
