void sub_14088b360(void *);
void sub_140175470(void *, unsigned long long);
void *sub_14088b7c0(void *s, unsigned int f)
{
    sub_14088b360(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
