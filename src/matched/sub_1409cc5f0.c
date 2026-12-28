void sub_1409cc020(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1409cc5f0(void *s, unsigned int f)
{
    sub_1409cc020(s);
    if (f & 1) sub_140175470(s, 0x98);
    return s;
}
