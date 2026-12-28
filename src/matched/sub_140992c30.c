void sub_140992730(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140992c30(void *s, unsigned int f)
{
    sub_140992730(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
