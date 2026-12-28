void sub_1409dc350(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1409dc4c0(void *s, unsigned int f)
{
    sub_1409dc350(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
