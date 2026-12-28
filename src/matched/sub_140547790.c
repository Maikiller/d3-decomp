void sub_140547410(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140547790(void *s, unsigned int f)
{
    sub_140547410(s);
    if (f & 1) sub_140175470(s, 0x1168);
    return s;
}
