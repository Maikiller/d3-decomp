void sub_1409722f0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1409727a0(void *s, unsigned int f)
{
    sub_1409722f0(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
