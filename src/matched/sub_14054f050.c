void sub_14054ef70(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14054f050(void *s, unsigned int f)
{
    sub_14054ef70(s);
    if (f & 1) sub_140175470(s, 0xe08);
    return s;
}
