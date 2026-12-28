void sub_14090faa0(void *);
void sub_140175470(void *, unsigned long long);
void *sub_140910ca0(void *s, unsigned int f)
{
    sub_14090faa0(s);
    if (f & 1) sub_140175470(s, 0x28);
    return s;
}
