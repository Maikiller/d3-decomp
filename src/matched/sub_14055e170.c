void sub_14055e130(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14055e170(void *s, unsigned int f)
{
    sub_14055e130(s);
    if (f & 1) sub_140175470(s, 0x490);
    return s;
}
