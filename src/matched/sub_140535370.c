void sub_140535200(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140535370(void *s, unsigned int f)
{
    sub_140535200(s);
    if (f & 1) sub_140175470(s, 0x548);
    return s;
}
