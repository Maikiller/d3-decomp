void sub_140ba0270(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140ba0310(void *s, unsigned int f)
{
    sub_140ba0270(s);
    if (f & 1) sub_140175470(s, 0x248);
    return s;
}
