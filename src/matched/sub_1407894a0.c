void sub_140787160(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1407894a0(void *s, unsigned int f)
{
    sub_140787160(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
