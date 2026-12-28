void sub_140a7ab60(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140a7aca0(void *s, unsigned int f)
{
    sub_140a7ab60(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
