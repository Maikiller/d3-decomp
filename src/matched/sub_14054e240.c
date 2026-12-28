void sub_14054dc20(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14054e240(void *s, unsigned int f)
{
    sub_14054dc20(s);
    if (f & 1) sub_140175470(s, 0xcb0);
    return s;
}
