void sub_140b7c160(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140b7c240(void *s, unsigned int f)
{
    sub_140b7c160(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
