void sub_1409fc5d0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1409fc720(void *s, unsigned int f)
{
    sub_1409fc5d0(s);
    if (f & 1) sub_140175470(s, 0x2a0);
    return s;
}
