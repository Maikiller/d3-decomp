void sub_140787b40(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14078a020(void *s, unsigned int f)
{
    sub_140787b40(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
