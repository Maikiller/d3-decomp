void sub_140851e80(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1408522a0(void *s, unsigned int f)
{
    sub_140851e80(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
