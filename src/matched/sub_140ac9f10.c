void sub_140ac9e80(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140ac9f10(void *s, unsigned int f)
{
    sub_140ac9e80(s);
    if (f & 1) sub_140175470(s, 0x98);
    return s;
}
