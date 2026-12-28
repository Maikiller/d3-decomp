void sub_1409b4c10(void *);
void sub_140175470(void *, unsigned long long);
void *sub_1409b4ef0(void *s, unsigned int f)
{
    sub_1409b4c10(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
