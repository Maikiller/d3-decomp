void sub_1407889a0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14078b020(void *s, unsigned int f)
{
    sub_1407889a0(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
