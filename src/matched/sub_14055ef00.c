void sub_14055eef0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14055ef00(void *s, unsigned int f)
{
    sub_14055eef0(s);
    if (f & 1) sub_140175470(s, 0x220);
    return s;
}
